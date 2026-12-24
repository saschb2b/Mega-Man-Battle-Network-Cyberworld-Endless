/* The iPhone's and the iPad's own, in UIKit (ios.h). The game's main is
 * SDL's here too: SDL_main.h names main.c's SDL_main, and this file's
 * main hands it to UIKit, as SDL2main's would. */
#import <UIKit/UIKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL.h>
#include <SDL_syswm.h>

#include "backup.h"
#include "ios.h"
#include "rom.h"
#include "bn5_ds.h"

/* (SDL_main.h names every main SDL_main, this one too: SDL's own
 * SDL_uikit_main.c undoes it the same way) */
#ifdef main
#undef main
#endif

int main(int argc, char *argv[]) {
	return SDL_UIKitRunApp(argc, argv, SDL_main);
}

/* ---- the ROMs: what a look takes, and what it refuses ---- */

/* A ROM the game takes, any edition rom.c knows: its slot, its SHA-1, its
 * copy's name (a Japanese cartridge's is the USA one's, as in
 * src/launcher/launcher_roms.c: one copy fills the slot), its size and the
 * name a player knows, "BN5 Double Team DS (USA)". */
typedef struct { const char *sha1, *file; long size; int slot; char tag[64]; } Known;

/* The copies a slot is filled by */
static const struct { int slot; const char *file; long size; } copies[] = {
	{ SLOT_BN6, "bn6g.gba", ROM_SIZE }, { SLOT_BN5, "bn5ds.nds", BN5_DS_SIZE },
	{ SLOT_BN4, "bn4rs.gba", ROM_SIZE }, { SLOT_BN4, "bn4bm.gba", ROM_SIZE },
};

/* `name`'s part after the series, "Double Team DS (USA)", behind the game's `tag` */
static void tag_of(Known *k, const char *tag, const char *name) {
	const char *game = strchr(name, ':');
	snprintf(k->tag, sizeof k->tag, "%s %s", tag, game ? game + 2 : name);
}

/* The edition a header names, a DS cartridge's code at 0x0C, a GBA one's
 * at 0xAC; false for any other game */
static bool known_rom(const uint8_t *head, Known *k) {
	const char *gba = (const char *)head + 0xAC;
	const RomLayout *bn6 = rom_edition(gba);
	const XRomLayout *x = xrom_edition((const char *)head + BN5_DS_CODE);
	if (!x || !x->ds) x = xrom_edition(gba);
	if (bn6) {
		*k = (Known){ .slot = SLOT_BN6, .sha1 = bn6->sha1, .file = copies[0].file, .size = ROM_SIZE };
		tag_of(k, "BN6", bn6->name);
	} else if (x) {
		*k = (Known){ .slot = 1 + xrom_of_code(x->code), .sha1 = x->sha1, .file = x->file, .size = x->ds ? BN5_DS_SIZE : ROM_SIZE };
		tag_of(k, x->tag, x->name);
	}
	return bn6 || x;
}
#define OTHER_GAME "not BN6 Gregar, BN5 Double Team DS or BN4 Red Sun or Blue Moon"
#define BN6_NAME "BN6 Cybeast Gregar (USA or Japan)"

/* The games in `bits`: "BN6 Gregar, BN5 and BN4" */
static NSString *tags_of(unsigned bits) {
	NSMutableArray<NSString *> *names = [NSMutableArray new];
	for (int s = 0; s < ROM_SLOTS; ++s)
		if (bits & (1u << s)) [names addObject:s == SLOT_BN6 ? @"BN6 Gregar" : @(xrom_layout(s - 1)->tag)];
	NSString *last = names.lastObject;
	if (names.count < 2) return last ?: @"";
	[names removeLastObject];
	return [NSString stringWithFormat:@"%@ and %@", [names componentsJoinedByString:@", "], last];
}

/* (a pick's folder whose .gba files are in iCloud, not on the phone: they
 * are sent for when there are this few, a ROM folder; a library's are not) */
#define CLOUD_FETCH 4

/* The kept folder (a bookmark), its name, and the files a look settled
 * ("path|size|date"), in the app's own preferences */
static NSString *const kFolder = @"romFolder", *const kFolderName = @"romFolderName", *const kSeen = @"romSeen";

/* What one look found: the ROMs it copied in, and each file it refused, with why */
@interface CWLook : NSObject
@property (nonatomic, copy) NSString *where;    /* the folder's name; nil for files picked */
@property (nonatomic) unsigned kept, had;       /* copied in now; offered, a copy kept already */
@property (nonatomic) int files, gba, bn;       /* files picked; .gba files seen; Battle Network ROMs refused (first in refused) */
@property (nonatomic, strong) NSMutableArray<NSString *> *refused, *zipped;
@property (nonatomic, strong) NSMutableArray<NSString *> *bnWhy;   /* why each Battle Network ROM was refused */
@property (nonatomic, strong) NSMutableArray<NSURL *> *cloud;      /* .gba files in iCloud, not on the phone */
@property (nonatomic) BOOL music;               /* BN5's GBA version kept, for its music */
@end

@implementation CWLook
- (instancetype)init {
	if ((self = [super init])) {
		_refused = [NSMutableArray new];
		_zipped = [NSMutableArray new];
		_bnWhy = [NSMutableArray new];
		_cloud = [NSMutableArray new];
	}
	return self;
}

- (void)refuse:(NSString *)name why:(NSString *)why battleNetwork:(BOOL)bn {
	NSString *line = [NSString stringWithFormat:@"%@: %@", name, why];
	if (bn) {
		[_refused insertObject:line atIndex:(NSUInteger)_bn++];
		[_bnWhy addObject:why];
	} else [_refused addObject:line];
}
@end

static NSString *changed(Known k) {
	return [NSString stringWithFormat:@"%s, but changed: patched, trimmed or a bad dump", k.tag];
}

/* A copy that fills `slot` kept in dir already */
static BOOL kept_slot(NSString *dir, int slot) {
	for (size_t i = 0; i < sizeof copies / sizeof *copies; ++i) {
		if (copies[i].slot != slot) continue;
		NSDictionary *a = [NSFileManager.defaultManager attributesOfItemAtPath:[dir stringByAppendingPathComponent:@(copies[i].file)] error:nil];
		if (a && a.fileSize == (unsigned long long)copies[i].size) return YES;
	}
	return NO;
}

/* url read as Files' providers want (coordinated), its path handed to `reader` */
static void coordinated(NSURL *url, void (^reader)(NSURL *at)) {
	NSError *err = nil;
	[[[NSFileCoordinator alloc] initWithFilePresenter:nil] coordinateReadingItemAtURL:url options:NSFileCoordinatorReadingWithoutChanges
		error:&err byAccessor:^(NSURL *at) { reader(at); }];
	if (err) NSLog(@"ROM look: %@ could not be read: %@", url.lastPathComponent, err.localizedDescription);
}

typedef struct { uint8_t bytes[0xB0]; int got; long size; } RomHead;

/* A file's header (its game code at 0xAC for GBA or 0x0C for DS) and size */
static RomHead head_of(NSURL *url) {
	__block RomHead h = { .got = -1, .size = -1 };
	coordinated(url, ^(NSURL *at) {
		FILE *f = fopen(at.fileSystemRepresentation, "rb");
		if (!f) return;
		h.got = (int)fread(h.bytes, 1, sizeof h.bytes, f);
		if (fseek(f, 0, SEEK_END) == 0) h.size = ftell(f);
		fclose(f);
	});
	return h;
}

/* ROM k copied into dir from url, its SHA-1 checked first (NULL: any
 * copy): nil when it is that ROM, unchanged, else why not */
static NSString *copy_in(NSURL *url, Known k, NSString *dir) {
	__block NSString *why = @"could not be read";
	NSString *to = [dir stringByAppendingPathComponent:@(k.file)], *part = [to stringByAppendingString:@".part"];
	[NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:nil];
	coordinated(url, ^(NSURL *at) {
		FILE *f = fopen(at.fileSystemRepresentation, "rb");
		if (!f) return;
		size_t size = (size_t)k.size;
		uint8_t *data = malloc(size + 1);
		size_t n = data ? fread(data, 1, size + 1, f) : 0;
		fclose(f);
		if (!data) return;
		char hex[41] = "";
		if (n == size) sha1_hex(data, n, hex);
		if (n != size || (k.sha1 && strcmp(hex, k.sha1))) why = changed(k);
		else {
			FILE *o = fopen(part.fileSystemRepresentation, "wb");
			BOOL ok = o && fwrite(data, 1, n, o) == n;
			if (o && fclose(o)) ok = NO;
			if (ok && rename(part.fileSystemRepresentation, to.fileSystemRepresentation) == 0) why = nil;
			else {
				remove(part.fileSystemRepresentation);
				why = @"the app could not keep it";
			}
		}
		free(data);
	});
	return why;
}

/* One file: told by its header's game code; BN6's or an extra one taken
 * (those `want` names) checked by their SHA-1 and copied into dir. YES when it is
 * settled (taken, refused, or the same as a copy kept), so a quick look
 * need not open it again; NO when it could not be read this time. */
static BOOL offer(NSURL *url, NSString *name, unsigned want, NSString *dir, CWLook *l) {
	RomHead h = head_of(url);
	if (h.got < 0) { [l refuse:name why:@"could not be read" battleNetwork:NO]; return NO; }
	if (h.got < (int)sizeof h.bytes) { [l refuse:name why:@"not a GBA or DS ROM" battleNetwork:NO]; return YES; }
	Known k;
	if (known_rom(h.bytes, &k)) {
		unsigned bit = 1u << k.slot;
		if (!(want & bit) || kept_slot(dir, k.slot)) { l.had |= bit; return YES; }
		NSString *why = h.size >= 0 && h.size != k.size ? changed(k) : copy_in(url, k, dir);
		if (why) [l refuse:name why:why battleNetwork:YES];
		else l.kept |= bit;
		return YES;
	}
	const RomRefusal *other = rom_other((const char *)h.bytes + 0xAC);
	[l refuse:name why:other ? @(other->why) : @OTHER_GAME battleNetwork:other != NULL];
	return YES;
}

/* BN5's GBA version picked: beside BN5's DS ROM it is kept for its music
 * alone, which the game takes from there and tells of
 * (src/audio/bn5_gba.h). Without that it is refused as any other */
static void offer_music(NSURL *url, unsigned want, NSString *dir, CWLook *l) {
	if (!kept_slot(dir, SLOT_BN5)) { offer(url, url.lastPathComponent, want, dir, l); return; }
	NSString *why = copy_in(url, (Known){ .file = "bn5c.gba", .size = ROM_SIZE, .slot = SLOT_BN5, .tag = "BN5's GBA version" }, dir);
	if (why) [l refuse:url.lastPathComponent why:why battleNetwork:YES];
	else l.music = YES;
}

static BOOL zipped(NSString *name, CWLook *l) {
	NSString *ext = name.pathExtension.lowercaseString;
	if (![ext isEqualToString:@"zip"] && ![ext isEqualToString:@"7z"] && ![ext isEqualToString:@"rar"]) return NO;
	[l.zipped addObject:name];
	return YES;
}

/* iCloud Drive lists a file not on the phone as ".name.icloud": its name, else nil */
static NSString *cloud_name(NSString *name) {
	if (name.length > 8 && [name hasPrefix:@"."] && [name hasSuffix:@".icloud"]) return [name substringWithRange:NSMakeRange(1, name.length - 8)];
	return nil;
}

/* A file a provider has not brought onto the phone yet */
static BOOL not_here(NSURL *url) {
	NSString *status = nil;
	[url getResourceValue:&status forKey:NSURLUbiquitousItemDownloadingStatusKey error:nil];
	return [status isEqualToString:NSURLUbiquitousItemDownloadingStatusNotDownloaded];
}

/* The folder's files, and those of the folders directly in it, offered.
 * A quick look (at a start, or the ROM screen's every three seconds) opens
 * only a ROM of a supported size not settled before. */
static void walk(NSURL *folder, int depth, unsigned want, NSString *dir, BOOL quick, NSMutableSet<NSString *> *seen, CWLook *l) {
	NSArray<NSURLResourceKey> *keys = @[ NSURLIsDirectoryKey, NSURLFileSizeKey, NSURLContentModificationDateKey ];
	NSArray<NSURL *> *items = [NSFileManager.defaultManager contentsOfDirectoryAtURL:folder includingPropertiesForKeys:keys options:0 error:nil];
	for (NSURL *item in items) {
		NSNumber *isDir = nil, *bytes = nil;
		NSDate *date = nil;
		[item getResourceValue:&isDir forKey:NSURLIsDirectoryKey error:nil];
		NSString *name = item.lastPathComponent, *cloud = cloud_name(name);
		if (isDir.boolValue) {
			if (depth > 0) walk(item, depth - 1, want, dir, quick, seen, l);
			continue;
		}
		if (cloud) {
			if ([cloud.pathExtension caseInsensitiveCompare:@"gba"] == NSOrderedSame || [cloud.pathExtension caseInsensitiveCompare:@"nds"] == NSOrderedSame) [l.cloud addObject:[folder URLByAppendingPathComponent:cloud]];
			continue;
		}
		if (zipped(name, l) || ([name.pathExtension caseInsensitiveCompare:@"gba"] != NSOrderedSame && [name.pathExtension caseInsensitiveCompare:@"nds"] != NSOrderedSame)) continue;
		[item getResourceValue:&bytes forKey:NSURLFileSizeKey error:nil];
		[item getResourceValue:&date forKey:NSURLContentModificationDateKey error:nil];
		NSString *key = [NSString stringWithFormat:@"%@|%lld|%.0f", item.path, bytes.longLongValue, date.timeIntervalSince1970];
		if (not_here(item)) { [l.cloud addObject:item]; continue; }
		l.gba += 1;
		if (quick && ((bytes.longLongValue != ROM_SIZE && bytes.longLongValue != BN5_DS_SIZE) || [seen containsObject:key])) continue;
		if (offer(item, name, want, dir, l)) [seen addObject:key];
	}
}

/* A look at a folder, its scope entered by the caller */
static CWLook *look_in(NSURL *folder, NSString *where, unsigned want, NSString *dir, BOOL quick) {
	CWLook *l = [CWLook new];
	l.where = where;
	NSUserDefaults *prefs = NSUserDefaults.standardUserDefaults;
	NSMutableSet<NSString *> *seen = [NSMutableSet setWithArray:[prefs stringArrayForKey:kSeen] ?: @[]];
	NSUInteger before = seen.count;
	coordinated(folder, ^(NSURL *at) { walk(at, 1, want, dir, quick, seen, l); });
	if (seen.count != before) [prefs setObject:(seen.count > 400 ? @[] : seen.allObjects) forKey:kSeen];
	NSLog(@"ROM look in %@: %d ROMs, kept %u, refused %@, %lu in iCloud", where, l.gba, l.kept, l.refused, (unsigned long)l.cloud.count);
	return l;
}

/* What the ROM screen says after a look that found no BN6: what was
 * there, and why each .gba was refused (the minifont's characters) */
static NSString *words(CWLook *l, BOOL sent) {
	NSMutableString *s = [NSMutableString new];
	if (l.where) [s appendString:l.gba == 0 && !l.cloud.count ? [NSString stringWithFormat:@"No .gba or .nds file in %@ or the folders in it.", l.where]
		: [NSString stringWithFormat:@"No " BN6_NAME " in %@.", l.where]];
	else [s appendString:l.files == 1 ? @"That is not " BN6_NAME "." : @"None of those is " BN6_NAME "."];
	NSUInteger shown = 0;
	for (NSString *r in l.refused) {
		if (shown == 4) break;
		[s appendFormat:@"\n%@", r];
		++shown;
	}
	if (l.refused.count > shown) [s appendFormat:@"\nand %lu more ROM files.", (unsigned long)(l.refused.count - shown)];
	for (NSUInteger k = 0; k < l.zipped.count && k < 2; ++k) [s appendFormat:@"\n%@ is zipped: unzip it first.", l.zipped[k]];
	if (l.cloud.count == 1) [s appendFormat:@"\n%@ is in iCloud, not on this phone yet: %@", l.cloud[0].lastPathComponent,
		sent ? @"downloading it. This screen looks again by itself." : @"download it in Files first."];
	else if (l.cloud.count) [s appendFormat:@"\n%lu ROM files are in iCloud, not on this phone yet: %@", (unsigned long)l.cloud.count,
		sent ? @"downloading them. This screen looks again by itself." : @"download BN6's in Files first."];
	unsigned others = (l.kept | l.had) & ~IOS_ROM_BN6;
	if (others) [s appendFormat:@"\n%@ %s kept, for when BN6 is here.", tags_of(others), others & (others - 1) ? "are" : "is"];
	return s;
}

static char pick_msg[1024];   /* (ios_pick_result) */
static char note[256];        /* (ios_rom_note) */
static BOOL fetching;         /* a pick sent for its folder's files in iCloud */

/* What a look that took BN6 says: the ROMs copied in, and from where */
static NSString *took_words(CWLook *l) {
	NSString *what = tags_of(l.kept);
	return l.where ? [NSString stringWithFormat:@"Took %@ from %@.", what, l.where] : [NSString stringWithFormat:@"Took %@.", what];
}

static void to_c(NSString *s, char *out, size_t n) {
	if (n) snprintf(out, n, "%s", s.UTF8String ?: "");
}

/* With BN6 kept, a Battle Network ROM refused beside it (BN5 Team ProtoMan,
 * say) is said over the game as it starts: the title says nothing of it */
static void leave_note(CWLook *l, BOOL bn6) {
	if (!bn6 || l.bn <= 0) return;
	NSString *s = [NSString stringWithFormat:@"Not taken: %@%@", l.bnWhy[0], l.bn > 1 ? [NSString stringWithFormat:@" (and %d more)", l.bn - 1] : @""];
	to_c(s, note, sizeof note);
}

int ios_rom_folder_look(const char *dir, unsigned want, char *msg, size_t msglen) {
	@autoreleasepool {
		NSUserDefaults *prefs = NSUserDefaults.standardUserDefaults;
		NSData *mark = [prefs dataForKey:kFolder];
		if (!mark) return -1;
		NSString *where = [prefs stringForKey:kFolderName] ?: @"your ROM folder";
		BOOL stale = NO;
		NSError *err = nil;
		NSURL *folder = [NSURL URLByResolvingBookmarkData:mark options:0 relativeToURL:nil bookmarkDataIsStale:&stale error:&err];
		if (!folder) {
			/* (moved off the phone, or deleted: forgotten; the ROMs kept are copies) */
			NSLog(@"ROM look: the folder %@ can't be opened any more: %@", where, err.localizedDescription);
			[prefs removeObjectForKey:kFolder];
			to_c([NSString stringWithFormat:@"The folder %@ can't be opened any more: choose it again.", where], msg, msglen);
			return -1;
		}
		BOOL scoped = [folder startAccessingSecurityScopedResource];
		if (stale) {
			NSData *fresh = [folder bookmarkDataWithOptions:NSURLBookmarkCreationMinimalBookmark includingResourceValuesForKeys:nil relativeToURL:nil error:nil];
			if (fresh) [prefs setObject:fresh forKey:kFolder];
		}
		CWLook *l = look_in(folder, where, want, @(dir), YES);
		if (scoped) [folder stopAccessingSecurityScopedResource];
		leave_note(l, !(want & IOS_ROM_BN6) || (l.kept & IOS_ROM_BN6));
		/* (the screen's words change only for a file newly refused) */
		if ((want & IOS_ROM_BN6) && !(l.kept & IOS_ROM_BN6) && l.refused.count) to_c(words(l, fetching), msg, msglen);
		return (int)l.kept;
	}
}

/* ---- the pickers ---- */

static int picked;   /* (ios_pick_result) */

@interface CWRomPicker : NSObject <UIDocumentPickerDelegate>
@property (nonatomic) int what;
@property (nonatomic, copy) NSString *dir;
@end

@implementation CWRomPicker
- (void)documentPicker:(UIDocumentPickerViewController *)controller didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls {
	(void)controller;
	@autoreleasepool {
		unsigned want = ROMS_REQUIRED;
		CWLook *l;
		fetching = NO;
		if (self.what == IOS_PICK_FOLDER) {
			NSURL *folder = urls.firstObject;
			if (!folder) { picked = -1; return; }
			BOOL scoped = [folder startAccessingSecurityScopedResource];
			/* (kept for the looks at later starts: a bookmark made in its scope) */
			NSUserDefaults *prefs = NSUserDefaults.standardUserDefaults;
			NSString *where = folder.lastPathComponent;
			NSData *mark = [folder bookmarkDataWithOptions:NSURLBookmarkCreationMinimalBookmark includingResourceValuesForKeys:nil relativeToURL:nil error:nil];
			if (mark) {
				[prefs setObject:mark forKey:kFolder];
				[prefs setObject:where forKey:kFolderName];
			}
			l = look_in(folder, where, want, self.dir, NO);
			/* (a ROM folder's files still in iCloud are sent for; a library's are not) */
			if (l.cloud.count && (NSUInteger)l.gba + l.cloud.count <= CLOUD_FETCH) {
				for (NSURL *u in l.cloud) [NSFileManager.defaultManager startDownloadingUbiquitousItemAtURL:u error:nil];
				fetching = YES;
			}
			if (scoped) [folder stopAccessingSecurityScopedResource];
		} else {
			/* (the picker's copies, in the app's tmp: looked at, then gone) */
			l = [CWLook new];
			l.files = (int)urls.count;
			NSMutableArray<NSURL *> *gba = [NSMutableArray new];   /* (BN5's GBA versions, after the DS ROM picked with them) */
			for (NSURL *u in urls) {
				RomHead h = head_of(u);
				if (h.got == (int)sizeof h.bytes && rom_bn5_gba(h.bytes, h.size)) { [gba addObject:u]; continue; }
				if (!zipped(u.lastPathComponent, l)) {
					l.gba += 1;
					offer(u, u.lastPathComponent, want, self.dir, l);
				}
				[NSFileManager.defaultManager removeItemAtURL:u error:nil];
			}
			for (NSURL *u in gba) {
				l.gba += 1;
				offer_music(u, want, self.dir, l);
				[NSFileManager.defaultManager removeItemAtURL:u error:nil];
			}
			NSLog(@"ROM look at %d files picked: kept %u, BN5's music %d, refused %@", l.files, l.kept, l.music, l.refused);
		}
		/* Keep the first rejection visible alongside the newly filled
		 * cartridges. Unrelated files in a library stay quiet. */
		BOOL mixed = l.files && (l.kept || l.music) && (l.refused.count || l.zipped.count);
		if (mixed) {
			NSString *reason = l.refused.firstObject ?: [@"Extract the ROM first. " stringByAppendingString:l.zipped.firstObject];
			to_c(reason, pick_msg, sizeof pick_msg);
		} else {
			to_c(l.kept & IOS_ROM_BN6 ? took_words(l) : words(l, fetching), pick_msg, sizeof pick_msg);
			leave_note(l, l.kept & IOS_ROM_BN6);
		}
		picked = mixed ? 2 : 1;
	}
}

- (void)documentPickerWasCancelled:(UIDocumentPickerViewController *)controller {
	(void)controller;
	picked = -1;
}
@end

static CWRomPicker *picker_delegate;

static UIWindow *window_of(void *window) {
	SDL_SysWMinfo info;
	SDL_VERSION(&info.version);
	if (!window || !SDL_GetWindowWMInfo((SDL_Window *)window, &info) || info.subsystem != SDL_SYSWM_UIKIT) return nil;
	return info.info.uikit.window;
}

void ios_pick_roms(void *window, const char *dir, int what) {
	@autoreleasepool {
		UIViewController *top = window_of(window).rootViewController;
		while (top.presentedViewController) top = top.presentedViewController;
		if (!top) { picked = -1; return; }
		if (!picker_delegate) picker_delegate = [CWRomPicker new];
		picker_delegate.dir = @(dir);
		picker_delegate.what = what;
		/* (a folder opened in place, its scope the app's to enter; files as copies) */
		UIDocumentPickerViewController *files = what == IOS_PICK_FOLDER
			? [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[ UTTypeFolder ]]
			: [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[ UTTypeData ] asCopy:YES];
		files.delegate = picker_delegate;
		files.allowsMultipleSelection = what == IOS_PICK_FILES;
		picked = 0;
		pick_msg[0] = 0;
		[top presentViewController:files animated:YES completion:nil];
	}
}

int ios_pick_result(char *msg, size_t msglen) {
	int r = picked;
	picked = 0;
	if (r && msglen) snprintf(msg, msglen, "%s", r > 0 ? pick_msg : "");
	return r;
}


bool ios_rom_folder_name(char *out, size_t n) {
	@autoreleasepool {
		NSUserDefaults *prefs = NSUserDefaults.standardUserDefaults;
		if (![prefs dataForKey:kFolder]) return false;
		to_c([prefs stringForKey:kFolderName] ?: @"your ROM folder", out, n);
		return true;
	}
}

void ios_rom_note(void *window) {
	@autoreleasepool {
		UIView *view = window_of(window).rootViewController.view;
		if (!note[0] || !view) return;
		UILabel *label = [UILabel new];
		label.text = @(note);
		note[0] = 0;
		label.numberOfLines = 0;
		label.textAlignment = NSTextAlignmentCenter;
		label.textColor = UIColor.whiteColor;
		label.font = [UIFont boldSystemFontOfSize:15];
		label.backgroundColor = [UIColor colorWithRed:16 / 255.0 green:54 / 255.0 blue:74 / 255.0 alpha:0.92];
		label.layer.cornerRadius = 8;
		label.layer.masksToBounds = YES;
		label.userInteractionEnabled = NO;
		CGRect safe = UIEdgeInsetsInsetRect(view.bounds, view.safeAreaInsets);
		CGSize fit = [label sizeThatFits:CGSizeMake(safe.size.width - 48, CGFLOAT_MAX)];
		label.frame = CGRectMake(safe.origin.x + (safe.size.width - fit.width - 24) / 2, CGRectGetMaxY(safe) - fit.height - 40, fit.width + 24, fit.height + 16);
		[view addSubview:label];
		[UIView animateWithDuration:0.4 delay:4.0 options:0 animations:^{ label.alpha = 0; } completion:^(BOOL done) { (void)done; [label removeFromSuperview]; }];
	}
}

void ios_haptic(void) {
	@autoreleasepool {
		static UIImpactFeedbackGenerator *tick;
		if (!tick) tick = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];
		[tick impactOccurred];
	}
}

void ios_safe_insets(void *window, float *top, float *left, float *bottom, float *right) {
	@autoreleasepool {
		UIEdgeInsets e = window_of(window).safeAreaInsets;
		*top = (float)e.top;
		*left = (float)e.left;
		*bottom = (float)e.bottom;
		*right = (float)e.right;
	}
}

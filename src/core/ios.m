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

/* The ROMs the game takes, as android/.../RomLook.java has them: their
 * header's game code, their SHA-1, their copy's name and the name a
 * player knows: BN6's (IOS_ROM_BN6), then each extra ROM's from its
 * layout (rom.h; bit IOS_ROM_X), taken where it is offered (xrom_offered:
 * BN5's; BN4's once its research switch is off) */
typedef struct { const char *code, *sha1, *file; char tag[64], named[48]; } Known;
#define KNOWN (1 + XROM_COUNT)
static Known edition(const XRomLayout *x) {
	Known k = { "BR5E", "89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6", "bn6g.gba", "BN6 Cybeast Gregar (USA)", "BN6 Gregar" };
	if (!x) return k;
	/* ("Mega Man Battle Network 5: Team Colonel (USA)" as "BN5 Team Colonel (USA)" and "BN5 Team Colonel") */
	const char *game = strchr(x->name, ':');
	game = game ? game + 2 : x->name;
	const char *region = strstr(game, " (");
	int len = region ? (int)(region - game) : (int)strlen(game);
	k = (Known){ x->code, x->sha1, x->file, "", "" };
	snprintf(k.tag, sizeof k.tag, "%s %s", x->tag, game);
	snprintf(k.named, sizeof k.named, "%s %.*s", x->tag, len, game);
	return k;
}
static Known known_rom(int i) {
	Known k = edition(xrom_layout(i - 1));
	if (i == 1 + XROM_BN5_COLONEL_US) {
		snprintf(k.tag, sizeof k.tag, "BN5");
		snprintf(k.named, sizeof k.named, "BN5 Team Colonel or Double Team DS");
	}
	if (i == 1 + XROM_BN4_RED_SUN_US) {
		snprintf(k.tag, sizeof k.tag, "BN4");
		snprintf(k.named, sizeof k.named, "BN4 Red Sun or Blue Moon");
	}
	return k;
}
static BOOL taken(int i) { return i == 0 || xrom_offered(i - 1); }
/* The other versions of the games taken, by their game code: a player
 * who has one is told which it is (rom.c names BN6's the same way; each
 * named where its game is taken, `of` its place in known_rom) */
static const struct { int of; const char *code, *why; } others[] = {
	{ 0, "BR6E", "BN6 Cybeast Falzar, not Gregar" },
	{ 0, "BR6P", "BN6 Cybeast Falzar (Europe), not Gregar (USA)" },
	{ 0, "BR6J", "Rockman EXE 6 Falzar (Japan), not BN6 Gregar (USA)" },
	{ 0, "BR5P", "BN6 Cybeast Gregar (Europe), not the USA version" },
	{ 0, "BR5J", "Rockman EXE 6 Gregar (Japan), not the USA version" },
	{ 1 + XROM_BN5_COLONEL_US, "BRBE", "BN5 Team ProtoMan, not Team Colonel" },
	{ 1 + XROM_BN5_COLONEL_US, "BRBP", "BN5 Team ProtoMan (Europe), not Team Colonel (USA)" },
	{ 1 + XROM_BN5_COLONEL_US, "BRBJ", "Rockman EXE 5 Team of Blues (Japan), not BN5 Team Colonel (USA)" },
	{ 1 + XROM_BN5_COLONEL_US, "BRKP", "BN5 Team Colonel (Europe), not the USA version" },
	{ 1 + XROM_BN5_COLONEL_US, "BRKJ", "Rockman EXE 5 Team of Colonel (Japan), not the USA version" },
	{ 1 + XROM_BN4_RED_SUN_US, "B4BJ", "Rockman EXE 4 Blue Moon (Japan), not the USA version" },
	{ 1 + XROM_BN4_RED_SUN_US, "B4WJ", "Rockman EXE 4 Red Sun (Japan), not the USA version" },
};

/* "not BN6 Gregar or BN5 Team Colonel": the games taken */
static NSString *other_game(void) {
	NSMutableArray<NSString *> *names = [NSMutableArray new];
	for (int i = 0; i < KNOWN; ++i)
		if (taken(i)) [names addObject:@(known_rom(i).named)];
	NSString *last = names.lastObject;
	[names removeLastObject];
	return names.count ? [NSString stringWithFormat:@"not %@ or %@", [names componentsJoinedByString:@", "], last] : [NSString stringWithFormat:@"not %@", last];
}

/* The ROMs in `bits` by their tags: "BN6 Cybeast Gregar (USA) and BN5 Team Colonel (USA)" */
static NSString *tags_of(unsigned bits) {
	NSMutableArray<NSString *> *names = [NSMutableArray new];
	for (int i = 0; i < KNOWN; ++i)
		if (bits & (1u << i)) [names addObject:@(known_rom(i).tag)];
	NSString *last = names.lastObject;
	if (names.count < 2) return last ?: @"";
	[names removeLastObject];
	return [NSString stringWithFormat:@"%@ and %@", [names componentsJoinedByString:@", "], last];
}
#define BN6_NAME "Mega Man Battle Network 6: Cybeast Gregar (USA)"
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

/* A copy kept in dir already (bn6g.gba, bn5c.gba, 8 MB) */
static BOOL kept_file(NSString *dir, const char *file) {
	NSDictionary *a = [NSFileManager.defaultManager attributesOfItemAtPath:[dir stringByAppendingPathComponent:@(file)] error:nil];
	return a && a.fileSize == (unsigned long long)(!strcmp(file, "bn5ds.nds") ? BN5_DS_SIZE : ROM_SIZE);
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

/* ROM i copied into dir from url, its SHA-1 checked first: nil when it is
 * that ROM, unchanged, else why not */
static NSString *copy_in(NSURL *url, Known k, NSString *dir) {
	__block NSString *why = @"could not be read";
	NSString *to = [dir stringByAppendingPathComponent:@(k.file)], *part = [to stringByAppendingString:@".part"];
	[NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:nil];
	coordinated(url, ^(NSURL *at) {
		FILE *f = fopen(at.fileSystemRepresentation, "rb");
		if (!f) return;
		size_t size = !strcmp(k.code, "A5TE") ? BN5_DS_SIZE : ROM_SIZE;
		uint8_t *data = malloc(size + 1);
		size_t n = data ? fread(data, 1, size + 1, f) : 0;
		fclose(f);
		if (!data) return;
		char hex[41] = "";
		if (n == size) sha1_hex(data, n, hex);
		if (n != size || strcmp(hex, k.sha1)) why = changed(k);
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
	BOOL ds = !memcmp(h.bytes + BN5_DS_CODE, "A5TE", 4);
	const char *code = (const char *)h.bytes + (ds ? BN5_DS_CODE : 0xAC);
	for (int i = 0; i < KNOWN; ++i) {
		if (!taken(i) || (i ? xrom_of_code(code) != i - 1 : memcmp(code, known_rom(0).code, 4))) continue;
		Known k = edition(i ? xrom_edition(code) : NULL);
		if (!(want & (1u << i)) || kept_file(dir, known_rom(i).file) ||
		    (i == 1 + XROM_BN5_COLONEL_US && kept_file(dir, xrom_edition("A5TE")->file)) ||
		    (i == 1 + XROM_BN4_RED_SUN_US && kept_file(dir, xrom_edition("B4BE")->file))) { l.had |= 1u << i; return YES; }
		NSString *why = h.size >= 0 && h.size != (ds ? BN5_DS_SIZE : ROM_SIZE) ? changed(k) : copy_in(url, k, dir);
		if (why) [l refuse:name why:why battleNetwork:YES];
		else l.kept |= 1u << i;
		return YES;
	}
	for (size_t k = 0; k < sizeof others / sizeof *others; ++k)
		if (taken(others[k].of) && !memcmp(h.bytes + 0xAC, others[k].code, 4)) { [l refuse:name why:@(others[k].why) battleNetwork:YES]; return YES; }
	[l refuse:name why:other_game() battleNetwork:NO];
	return YES;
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
	for (int i = 1; i < KNOWN; ++i)
		if ((l.kept | l.had) & (1u << i)) [s appendFormat:@"\n%s is kept, for when BN6 is here.", known_rom(i).tag];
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
		unsigned want = IOS_ROM_BN6;
		for (int i = 0; i < XROM_COUNT; ++i)
			if (xrom_offered(i)) want |= IOS_ROM_X(i);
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
			for (NSURL *u in urls) {
				if (!zipped(u.lastPathComponent, l)) {
					l.gba += 1;
					offer(u, u.lastPathComponent, want, self.dir, l);
				}
				[NSFileManager.defaultManager removeItemAtURL:u error:nil];
			}
			NSLog(@"ROM look at %d files picked: kept %u, refused %@", l.files, l.kept, l.refused);
		}
		/* Keep the first rejection visible alongside the newly filled
		 * cartridges. Unrelated files in a library stay quiet. */
		BOOL mixed = l.files && l.kept && (l.refused.count || l.zipped.count);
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

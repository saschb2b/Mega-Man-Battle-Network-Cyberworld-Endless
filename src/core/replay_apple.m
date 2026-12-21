#include "replay_gallery.h"

#ifdef CW_IOS
#import <UIKit/UIKit.h>
#else
#import <AppKit/AppKit.h>
#endif
#include <SDL.h>
#include <SDL_syswm.h>
#include "platform.h"

bool replay_share_apple(const char *path, bool present) {
	@autoreleasepool {
		SDL_SysWMinfo info;
		SDL_VERSION(&info.version);
		if (!SDL_GetWindowWMInfo(P.window, &info)) return false;
		NSString *name = [NSString stringWithUTF8String:path];
		if (!name || ![NSFileManager.defaultManager isReadableFileAtPath:name]) return false;
		NSURL *file = [NSURL fileURLWithPath:name];
#ifdef CW_IOS
		if (info.subsystem != SDL_SYSWM_UIKIT) return false;
		UIViewController *top = info.info.uikit.window.rootViewController;
		if (!top || top.presentedViewController) return false;
		if (!present) return true;
		UIActivityViewController *sheet = [[UIActivityViewController alloc] initWithActivityItems:@[file] applicationActivities:nil];
		sheet.popoverPresentationController.sourceView = top.view;
		sheet.popoverPresentationController.sourceRect = top.view.bounds;
		sheet.popoverPresentationController.permittedArrowDirections = 0;
		[top presentViewController:sheet animated:YES completion:nil];
#else
		if (info.subsystem != SDL_SYSWM_COCOA) return false;
		NSView *view = info.info.cocoa.window.contentView;
		if (!view) return false;
		if (!present) return true;
		NSSharingServicePicker *sheet = [[NSSharingServicePicker alloc] initWithItems:@[file]];
		[sheet showRelativeToRect:view.bounds ofView:view preferredEdge:NSMinYEdge];
#endif
		return true;
	}
}

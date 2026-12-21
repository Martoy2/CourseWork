#include "title_bar.h"

#import <AppKit/AppKit.h>

// страница закрывает верх окна, поэтому тащить его можно за эту невидимую полосу
@interface DragView : NSView
@end

@implementation DragView
- (void)mouseDown:(NSEvent*)event {
    [self.window performWindowDragWithEvent:event];
}
@end

namespace app {
    void HideTitleBar(void* handle) {
        auto window = (__bridge NSWindow*)handle;
        auto page = window.contentView;

        window.titlebarAppearsTransparent = YES;
        window.titleVisibility = NSWindowTitleHidden;
        window.styleMask |= NSWindowStyleMaskFullSizeContentView;
        window.toolbar = [[NSToolbar alloc] init]; // отступ кнопок, как в Finder
        window.collectionBehavior = NSWindowCollectionBehaviorFullScreenNone;

        auto drag = [[DragView alloc] initWithFrame:NSMakeRect(0, 0, page.bounds.size.width, 52)];
        drag.autoresizingMask = NSViewWidthSizable | NSViewMaxYMargin;
        [page addSubview:drag];
    }
}

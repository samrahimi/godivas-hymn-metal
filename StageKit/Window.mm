#import <Cocoa/Cocoa.h>
#import <MetalKit/MetalKit.h>
#import <QuartzCore/QuartzCore.h>

#include "Game.h"
#include "Renderer.h"
#include "Scene.h"
#include "Window.h"

namespace StageKit {

struct WindowLoop {
    Application &app;
    const AtlasConfig &atlas;
    int width;
    bool keepRunning;
    Renderer renderer{};
    Clock clock{};
    double last = 0, simulated = 0;

    void start(id<MTLDevice> device) {
        renderer.init(device, width, atlas);
        renderer.paintUI = [this](CGContextRef context) { app.paintUI(context); };
        app.start();
        last = CACurrentMediaTime();
    }

    void focus(bool active) {
        app.releaseKeys();
        app.focus(active);
        app.resetClock();
    }

    bool display(id<CAMetalDrawable> drawable) {
        if (app.finished) return false;
        app.frame(renderer.frames);
        if (app.finished) return false;
        double now = CACurrentMediaTime();
        if (app.resetPending) {
            clock.reset();
            last = now;
            app.resetPending = false;
        }
        clock.update(now - last, [&](float dt) {
            if (!app.finished && !app.resetPending) {
                app.tick(dt);
                simulated += Clock::step;
            }
        });
        last = now;
        if (app.finished) return false;
        reset(float(simulated));
        app.draw();
        renderer.render(drawable.texture, drawable);
        return true;
    }
};

} // namespace StageKit

// AppKit owns the view, runWindow owns the loop. The delegate disconnects the
// view before the loop (and thus its callbacks and Metal resources) goes away.
@interface StageKitView : MTKView <MTKViewDelegate, NSWindowDelegate> {
    StageKit::WindowLoop *loop;
    NSTrackingArea *area;
}
- (void)begin:(StageKit::WindowLoop *)state;
- (void)finish;
@end

@implementation StageKitView
- (BOOL)acceptsFirstResponder {
    return YES;
}
- (BOOL)acceptsFirstMouse:(NSEvent *)event {
    return YES;
}

- (void)begin:(StageKit::WindowLoop *)state {
    loop = state;
    self.colorPixelFormat = MTLPixelFormatBGRA8Unorm;
    self.framebufferOnly = YES;
    self.preferredFramesPerSecond = 60;
    self.paused = YES;
    self.enableSetNeedsDisplay = NO;
    self.autoResizeDrawable = YES;
    loop->start(self.device);
    self.delegate = self;
    self.paused = NO;
}

- (void)finish {
    self.paused = YES;
    self.delegate = nil;
    if (loop) loop->renderer.wait();
    loop = nullptr;
}

- (void)mtkView:(MTKView *)view drawableSizeWillChange:(CGSize)size {
}
- (void)drawInMTKView:(MTKView *)view {
    @autoreleasepool {
        id<CAMetalDrawable> draw = view.currentDrawable;
        if (draw && loop && !loop->display(draw)) [self.window close];
    }
}

- (void)keyDown:(NSEvent *)e {
    if (e.modifierFlags & NSEventModifierFlagCommand) {
        [super keyDown:e];
        return;
    }
    loop->app.dispatchKey(e.keyCode, true, e.isARepeat);
}
- (void)keyUp:(NSEvent *)e {
    loop->app.dispatchKey(e.keyCode, false);
}

- (void)updateTrackingAreas {
    [super updateTrackingAreas];
    if (area) [self removeTrackingArea:area];
    NSTrackingAreaOptions flags = NSTrackingMouseEnteredAndExited | NSTrackingMouseMoved |
                                  NSTrackingActiveInKeyWindow | NSTrackingInVisibleRect;
    area = [[NSTrackingArea alloc] initWithRect:NSZeroRect options:flags owner:self userInfo:nil];
    [self addTrackingArea:area];
}

// Invert the renderer's aspect-preserving viewport. Ignore presses in the
// letterbox bars, but always forward releases so dragging out cannot latch input.
- (BOOL)track:(NSEvent *)event {
    NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
    NSSize size = self.bounds.size;
    double s = std::min(size.width / StageKit::uiW, size.height / StageKit::uiH);
    if (s <= 0) return NO;
    float x = (p.x - size.width * .5) / s + StageKit::uiW * .5;
    float y = (size.height * .5 - p.y) / s + StageKit::uiH * .5;
    bool inside = x >= 0 && y >= 0 && x < StageKit::uiW && y < StageKit::uiH;
    bool hot = loop->app.pointer(inside ? x : -1, inside ? y : -1);
    [(inside && hot ? NSCursor.pointingHandCursor : NSCursor.arrowCursor) set];
    return inside;
}

- (void)mouseMoved:(NSEvent *)e {
    [self track:e];
}
- (void)mouseDragged:(NSEvent *)e {
    [self track:e];
}
- (void)rightMouseDragged:(NSEvent *)e {
    [self track:e];
}
- (void)mouseExited:(NSEvent *)e {
    loop->app.pointer(-1, -1);
    [NSCursor.arrowCursor set];
}
- (void)mouseDown:(NSEvent *)e {
    if ([self track:e]) loop->app.button(0, true);
}
- (void)mouseUp:(NSEvent *)e {
    loop->app.button(0, false);
}
- (void)rightMouseDown:(NSEvent *)e {
    if ([self track:e]) loop->app.button(1, true);
}
- (void)rightMouseUp:(NSEvent *)e {
    loop->app.button(1, false);
}
- (void)scrollWheel:(NSEvent *)e {
    if (e.momentumPhase == NSEventPhaseNone) loop->app.scroll(e.scrollingDeltaY);
}
- (void)windowDidResignKey:(NSNotification *)n {
    if (!loop->keepRunning) {
        loop->focus(false);
        self.paused = YES;
    }
}
- (void)windowDidBecomeKey:(NSNotification *)n {
    if (!loop->keepRunning) {
        loop->focus(true);
        self.paused = NO;
    }
}
- (void)windowWillClose:(NSNotification *)n {
    self.paused = YES;
    [NSApp stop:nil];
    // A display callback may close the window while AppKit waits for input.
    [NSApp postEvent:[NSEvent otherEventWithType:NSEventTypeApplicationDefined
                                        location:NSZeroPoint
                                   modifierFlags:0
                                       timestamp:0
                                    windowNumber:0
                                         context:nil
                                         subtype:0
                                           data1:0
                                           data2:0]
             atStart:YES];
}
@end

@interface StageKitDelegate : NSObject <NSApplicationDelegate>
@property(nonatomic) StageKit::WindowLoop *loop;
@property(nonatomic, strong) NSString *title;
@property(nonatomic, strong) NSWindow *window;
@property(nonatomic, strong) StageKitView *view;
@property(nonatomic, strong) id<MTLDevice> gpu;
@end

@implementation StageKitDelegate
- (void)applicationDidFinishLaunching:(NSNotification *)n {
    @autoreleasepool {
        NSRect area = NSScreen.mainScreen.visibleFrame;
        double width =
            floor(std::min(1360., std::min(area.size.width * .89, (area.size.height - 70) * 1.61)));
        NSRect rect = NSMakeRect(0, 0, width, width * 9 / 16);
        NSUInteger style = NSWindowStyleMaskTitled | NSWindowStyleMaskResizable |
                           NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable;
        self.window = [[NSWindow alloc] initWithContentRect:rect
                                                  styleMask:style
                                                    backing:NSBackingStoreBuffered
                                                      defer:NO];
        self.window.title = self.title;
        self.window.releasedWhenClosed = NO;
        self.window.minSize = NSMakeSize(800, 489);
        self.window.collectionBehavior = NSWindowCollectionBehaviorFullScreenPrimary;
        self.window.backgroundColor = [NSColor colorWithRed:.03 green:.03 blue:.08 alpha:1];
        self.window.acceptsMouseMovedEvents = YES;
        self.view = [[StageKitView alloc] initWithFrame:rect device:self.gpu];
        self.window.contentView = self.view;
        self.window.delegate = self.view;
        [self.view begin:self.loop];
        [self.window center];
        [self.window makeKeyAndOrderFront:nil];
        [self.window makeFirstResponder:self.view];
        [NSApp activateIgnoringOtherApps:YES];
    }
}
@end

namespace StageKit {

static void menu(NSString *title) {
    NSMenu *bar = [NSMenu new];
    NSMenuItem *root = [NSMenuItem new];
    [bar addItem:root];
    NSMenu *app = [NSMenu new];
    root.submenu = app;
    [app addItemWithTitle:[@"Hide " stringByAppendingString:title]
                   action:@selector(hide:)
            keyEquivalent:@"h"];
    [app addItemWithTitle:@"Minimize" action:@selector(performMiniaturize:) keyEquivalent:@"m"];
    [app addItemWithTitle:@"Close" action:@selector(performClose:) keyEquivalent:@"w"];
    [app addItem:[NSMenuItem separatorItem]];
    [app addItemWithTitle:[@"Quit " stringByAppendingString:title]
                   action:@selector(terminate:)
            keyEquivalent:@"q"];
    NSMenuItem *viewItem = [NSMenuItem new];
    [bar addItem:viewItem];
    NSMenu *viewMenu = [[NSMenu alloc] initWithTitle:@"View"];
    viewItem.submenu = viewMenu;
    auto item = [viewMenu addItemWithTitle:@"Enter Full Screen"
                                    action:@selector(toggleFullScreen:)
                             keyEquivalent:@"f"];
    item.keyEquivalentModifierMask = NSEventModifierFlagControl | NSEventModifierFlagCommand;
    NSApp.mainMenu = bar;
}

int runWindow(Application &app, const char *title, const AtlasConfig &atlas, int width,
              bool keepRunningInBackground) {
    @autoreleasepool {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
        WindowLoop loop{app, atlas, width, keepRunningInBackground};
        StageKitDelegate *delegate = [StageKitDelegate new];
        delegate.loop = &loop;
        delegate.title = [NSString stringWithUTF8String:title];
        delegate.gpu = MTLCreateSystemDefaultDevice();
        if (!delegate.gpu) {
            NSAlert *alert = [NSAlert new];
            alert.messageText = @"A Metal-capable Mac is required.";
            [alert runModal];
            return 2;
        }
        menu(delegate.title);
        NSApp.delegate = delegate;
        [NSApp run];
        NSApp.delegate = nil;
        delegate.window.delegate = nil;
        [delegate.view finish];
        delegate.loop = nullptr;
    }
    return 0;
}

} // namespace StageKit

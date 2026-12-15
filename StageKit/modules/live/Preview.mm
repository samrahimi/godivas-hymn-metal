#import <AppKit/AppKit.h>
#import <QuartzCore/QuartzCore.h>
#include <algorithm>
#include "Build.h"
#include "Worker.h"

@interface Preview : NSObject <NSApplicationDelegate, NSWindowDelegate> {
  @public
    Live::Build build;
  @private
    NSWindow *window;
    NSTimer *timer;
    NSTask *compiler;
    LiveWorker *current;
    NSString *status;
    std::vector<Live::Key> history;
    bool held[128];
    bool building, busy, redraw;
    double nextWatch, rebuildAt, previous;
}
- (void)begin;
- (void)finish;
@end

@implementation Preview
- (void)title {
    if (!window) return;
    window.title = [NSString stringWithFormat:@"StageKit    /    %@    ·    %@    ·    %.2f s    %@",
        build.source.lastPathComponent, status, build.time, build.paused ? @"Paused" : @""];
}
- (void)report:(NSString *)message {
    status = message;
    fprintf(stderr, "StageKit live: %s (%.3f s)\n", message.UTF8String, build.time);
    [self title];
}

- (void)present:(NSData *)pixels {
    const int w = build.width;
    auto data = CGDataProviderCreateWithCFData((__bridge CFDataRef)pixels);
    auto space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto image = CGImageCreate(w, w * 9 / 16, 8, 32, w * 4, space,
        kCGBitmapByteOrder32Little | kCGImageAlphaPremultipliedFirst, data,
        nullptr, true, kCGRenderingIntentDefault);
    CGDataProviderRelease(data);
    CGColorSpaceRelease(space);
    if (build.snapshot) {
        auto bitmap = [[NSBitmapImageRep alloc] initWithCGImage:image];
        NSData *png = [bitmap representationUsingType:NSBitmapImageFileTypePNG properties:@{}];
        if (![png writeToFile:build.snapshot atomically:YES]) [self report:@"Cannot save PNG"];
    } else {
        [CATransaction begin];
        [CATransaction setDisableActions:YES];
        window.contentView.layer.contents = (__bridge id)image;
        [CATransaction commit];
    }
    CGImageRelease(image);
}

- (void)compiled:(int)result {
    compiler = nil;
    building = false;
    if (build.changed()) rebuildAt = CACurrentMediaTime() + .12;
    build.refresh(result == 0);
    if (rebuildAt) return; // Another edit landed during this build.
    if (result != 0) {
        [self report:@"Build failed — fix the error and save"];
        return;
    }

    auto candidate = [[LiveWorker alloc] initWithExecutable:build.file(@"scene") width:build.width];
    if (!candidate) {
        [self report:@"Cannot start worker"];
        return;
    }
    // The last working revision keeps playing until the new one returns a
    // complete frame. A crash at startup leaves that revision untouched.
    building = true;
    auto at = build.time;
    auto inputs = history.size();
    [candidate render:at keys:history done:^(NSData *pixels) {
        self->building = false;
        if (self->rebuildAt) return;
        if (!pixels) {
            [self report:@"First frame failed — check the scene"];
            return;
        }
        if (!self->build.snapshot) self->current = candidate;
        self->busy = false;
        [self report:@"Loaded"];
        // The first frame proves the build works. When the clock is moving,
        // request the current time again so initialization never rewinds it.
        if (self->build.paused) {
            if (at == self->build.time && inputs == self->history.size()) [self present:pixels];
            else self->redraw = true;
        }
    }];
}

- (void)compile {
    rebuildAt = 0;
    building = true;
    [self report:@"Building"];
    compiler = build.compiler();
    __weak Preview *owner = self;
    compiler.terminationHandler = ^(NSTask *task) {
        dispatch_async(dispatch_get_main_queue(), ^{ [owner compiled:task.terminationStatus]; });
    };
    NSError *error = nil;
    if (![compiler launchAndReturnError:&error]) {
        NSLog(@"%@", error);
        [self compiled:1];
    }
}

- (void)update:(NSTimer *)sender {
    double now = CACurrentMediaTime();
    if (current && !build.paused) build.time += std::min(.125, now - previous);
    previous = now;
    if (now >= nextWatch) {
        nextWatch = now + .12;
        if (build.changed()) rebuildAt = now + .12;
        [self title];
    }
    if (!building && rebuildAt && now >= rebuildAt) [self compile];
    if (!current || busy || (build.paused && !redraw)) return;
    busy = true;
    redraw = false;
    auto revision = current;
    [revision render:build.time keys:history done:^(NSData *pixels) {
        if (revision != self->current) return;
        self->busy = false;
        if (pixels) [self present:pixels];
        else {
            self->current = nil;
            [self report:@"Preview stopped — edit to restart"];
        }
    }];
}

- (void)record:(uint16_t)code down:(bool)down repeat:(bool)repeat {
    if (code >= 128) return;
    held[code] = down;
    history.push_back({uint64_t(build.time * 120), code, down, repeat});
    redraw = true;
}

- (void)windowDidResignKey:(NSNotification *)note {
    for (uint16_t code = 0; code < 128; ++code)
        if (held[code]) [self record:code down:false repeat:false];
}

- (NSEvent *)handleKey:(NSEvent *)event {
    if (!event.window || event.window != window) return event;
    if (event.modifierFlags & NSEventModifierFlagCommand) {
        if (event.type != NSEventTypeKeyDown) return event;
        NSString *key = event.charactersIgnoringModifiers;
        if ([key isEqual:@"q"] || [key isEqual:@"w"]) [window close];
        else if ([key isEqual:@"b"]) rebuildAt = CACurrentMediaTime();
        else if ([key isEqual:@"p"] && !event.isARepeat) build.paused = !build.paused;
        else return event;
        return nil;
    }
    if (event.keyCode == 53) {
        [window close];
        return nil;
    }
    if (build.game) {
        [self record:event.keyCode down:event.type == NSEventTypeKeyDown repeat:event.isARepeat];
        return nil;
    }
    if (event.type == NSEventTypeKeyUp) return event;
    switch (event.keyCode) {
        case 49: if (!event.isARepeat) build.paused = !build.paused; break;
        case 123: case 124:
            build.paused = true;
            build.time = std::max(0., build.time + (event.keyCode == 123 ? -1 : 1) / 60.);
            break;
        case 15: build.time = 0; break; // R
        case 11: rebuildAt = CACurrentMediaTime(); break; // B
        default: return event;
    }
    redraw = true;
    [self title];
    return nil;
}

- (void)windowWillClose:(NSNotification *)note {
    [NSApp stop:nil];
}

- (void)applicationDidFinishLaunching:(NSNotification *)note {
    auto style = NSWindowStyleMaskTitled | NSWindowStyleMaskResizable | NSWindowStyleMaskClosable |
                 NSWindowStyleMaskMiniaturizable;
    CGFloat w = std::min(1056., NSScreen.mainScreen.visibleFrame.size.width * .78);
    window = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, w, w*9/16)
        styleMask:style backing:NSBackingStoreBuffered defer:NO];
    window.delegate = self;
    window.releasedWhenClosed = NO;
    window.contentView.layer = [CALayer layer];
    window.contentView.wantsLayer = YES;
    window.contentView.layer.backgroundColor = NSColor.blackColor.CGColor;
    window.contentView.layer.contentsGravity = kCAGravityResizeAspect;
    [NSEvent addLocalMonitorForEventsMatchingMask:NSEventMaskKeyDown | NSEventMaskKeyUp
                                         handler:^NSEvent *(NSEvent *event) {
        return [self handleKey:event];
    }];
    [window center];
    [window makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];
    [self begin];
}

- (void)begin {
    timer = [NSTimer scheduledTimerWithTimeInterval:build.snapshot ? .1 : 1./60
                                            target:self selector:@selector(update:)
                                          userInfo:nil repeats:YES];
    previous = CACurrentMediaTime();
    [self compile];
}
- (void)finish {
    [timer invalidate];
    current = nil;
    if (compiler.running) [compiler terminate];
}
@end

int main(int argc, char **argv) {
    @autoreleasepool {
        auto preview = [Preview new];
        if (argc < 4 || !preview->build.parse(argc, argv)) {
            fprintf(stderr, "StageKit live: check the scene path and options. See StageKit/live --help.\n");
            return 1;
        }
        if (preview->build.snapshot) {
            [preview begin];
            while (true) @autoreleasepool {
                [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:.5]];
            }
        } else {
            [NSApplication sharedApplication];
            [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
            NSApp.delegate = preview;
            [NSApp run];
        }
        [preview finish];
    }
    return 0;
}

#pragma once
#import <Foundation/Foundation.h>
#include <sys/socket.h>
#include <vector>
#include "Channel.h"

// Each worker renders at most one frame ahead. Discarding a build closes
// its private channel and reclaims all its static and GPU resources.
@interface LiveWorker : NSObject {
    int channel;
    NSTask *task;
    NSUInteger bytes, cursor;
}
- (instancetype)initWithExecutable:(NSString *)path width:(int)width;
- (void)render:(double)seconds keys:(const std::vector<Live::Key> &)history
          done:(void (^)(NSData *))done;
@end

@implementation LiveWorker
- (instancetype)initWithExecutable:(NSString *)path width:(int)width {
    if (!(self = [super init])) return nil;
    channel = -1;
    int pair[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, pair) < 0) return nil;
    channel = pair[0];
    int on = 1;
    timeval limit{10, 0};
    setsockopt(channel, SOL_SOCKET, SO_NOSIGPIPE, &on, sizeof(on));
    setsockopt(channel, SOL_SOCKET, SO_RCVTIMEO, &limit, sizeof(limit));
    task = [NSTask new];
    auto other = [[NSFileHandle alloc] initWithFileDescriptor:pair[1] closeOnDealloc:YES];
    task.standardInput = other;
    task.executableURL = [NSURL fileURLWithPath:path];
    task.arguments = @[@(width).stringValue];
    NSError *error = nil;
    if (![task launchAndReturnError:&error]) {
        NSLog(@"%@", error);
        return nil;
    }
    [other closeFile];
    bytes = width * (width * 9 / 16) * 4;
    return self;
}
- (void)dealloc {
    if (channel >= 0) close(channel);
    if (task.running) [task terminate];
}
- (void)render:(double)seconds keys:(const std::vector<Live::Key> &)history
          done:(void (^)(NSData *))done {
    // Copy the input delta before going off-thread. A replacement starts
    // with cursor zero, so it also receives the full history.
    auto delta = [NSMutableData dataWithLength:sizeof(Live::Frame)];
    Live::Frame frame{seconds, history.size() - cursor};
    memcpy(delta.mutableBytes, &frame, sizeof(frame));
    if (frame.keys) [delta appendBytes:history.data() + cursor length:frame.keys * sizeof(Live::Key)];
    cursor = history.size();
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        @autoreleasepool {
            auto pixels = [NSMutableData dataWithLength:self->bytes];
            bool ok = Live::transfer(self->channel, delta.mutableBytes, delta.length, true) &&
                      Live::transfer(self->channel, pixels.mutableBytes, pixels.length, false);
            dispatch_async(dispatch_get_main_queue(), ^{ done(ok ? pixels : nil); });
        }
    });
}
@end

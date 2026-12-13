#import <Foundation/Foundation.h>
#include "../../../StageKit/Offline.h"
#include "../../shared/Content.h"

using namespace StageKit;
using Godiva::skule, Godiva::varsityT;
#ifndef SCENE
#define SCENE "show.h"
#endif
#include SCENE

int main(int argc,char** argv) {
    @autoreleasepool {
        NSString *folder = NSBundle.mainBundle.executablePath.stringByDeletingLastPathComponent;
        Godiva::load([folder stringByAppendingPathComponent:@"../../shared"].fileSystemRepresentation);
        return renderCLI(argc, argv, [](float seconds) {
            Godiva::begin(seconds);
            scene();
        }, Godiva::atlas());
    }
}

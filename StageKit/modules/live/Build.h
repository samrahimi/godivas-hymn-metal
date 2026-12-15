#pragma once
#import <Foundation/Foundation.h>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <map>
#include <string>
#include <sys/stat.h>
#include <vector>

namespace Live {
using std::string;

// Parse the Make-style dependency file produced by clang -MMD. Watch only
// files this scene used, including project headers outside its directory.
inline void dependencies(const string &path, std::vector<string> &files) {
    std::ifstream input(path);
    input.ignore(32, ':'); // -MT live
    string name;
    char c;
    while (input.get(c)) {
        if (c == '\\' && input.get(c)) {
            if (c != '\n') name += c;
        } else if (isspace(static_cast<unsigned char>(c))) {
            if (!name.empty()) files.push_back(name);
            name.clear();
        } else {
            if (c == '$' && input.peek() == '$') input.get();
            name += c;
        }
    }
    if (!name.empty()) files.push_back(name);
}

struct Build {
    NSString *kit, *scratch, *source, *snapshot, *function, *game;
    NSMutableArray<NSString *> *modules = [NSMutableArray array];
    int width = 960;
    double time = 0;
    bool paused = false;
    std::vector<string> extra;
    std::map<string, std::pair<ino_t, double>> watched;

    bool parse(int argc, char **argv) {
        kit = @(argv[1]);
        scratch = @(argv[2]);
        for (int i = 3; i < argc; i++) {
            NSString *arg = @(argv[i]);
            if ([arg isEqual:@"--mesh"] || [arg isEqual:@"--physics"]) [modules addObject:arg];
            else if ([arg isEqual:@"--paused"]) paused = true;
            else if (![arg hasPrefix:@"-"] && !source) source = arg;
            else if (++i >= argc) return false;
            else if ([arg isEqual:@"--draw"]) function = @(argv[i]);
            else if ([arg isEqual:@"--game"]) game = @(argv[i]);
            else if ([arg isEqual:@"--headless"]) snapshot = @(argv[i]);
            else if ([arg isEqual:@"--watch"]) extra.emplace_back(argv[i]);
            else if ([arg isEqual:@"--time"] || [arg isEqual:@"--width"]) {
                char *end;
                double value = std::strtod(argv[i], &end);
                if (!*argv[i] || *end || !std::isfinite(float(value)) || value < 0) return false;
                if ([arg isEqual:@"--time"]) time = value;
                else if (value < 64 || value > 3840 || value != std::floor(value)) return false;
                else width = int(value);
            } else return false;
        }
        if ((game && (function || time * 120 >= double(UINT64_MAX))) ||
            !source || ![NSFileManager.defaultManager fileExistsAtPath:source] ||
            (snapshot && ![snapshot.pathExtension.lowercaseString isEqual:@"png"])) return false;
        if (snapshot) paused = true;
        extra.emplace_back(source.fileSystemRepresentation);
        refresh();
        return true;
    }

    static auto stamp(const string &path) {
        struct stat st = {};
        stat(path.c_str(), &st);
        const auto &t = st.st_mtimespec;
        return std::make_pair(st.st_ino, t.tv_sec + 1.e-9 * t.tv_nsec);
    }
    bool changed() {
        bool dirty = false;
        for (auto &[path, last] : watched) {
            auto now = stamp(path);
            if (last != now) dirty = true;
            last = now;
        }
        return dirty;
    }
    void refresh(bool success = false) {
        // Keep the old include list when preprocessing fails.
        if (success) watched.clear();
        auto files = extra;
        dependencies(file(@"scene.d").fileSystemRepresentation, files);
        for (const auto &path : files) watched[path] = stamp(path);
    }
    NSString *file(NSString *leaf) const {
        return [scratch stringByAppendingPathComponent:leaf];
    }
    NSTask *compiler() const {
        auto task = [NSTask new];
        task.executableURL = [NSURL fileURLWithPath:[kit stringByAppendingPathComponent:@"compile"]];
        NSString *absolute = [NSURL fileURLWithPath:source].absoluteURL.path;
        NSString *callback = game ? [@"-DSTAGEKIT_LIVE_GAME=" stringByAppendingString:game]
                                  : [@"-DSTAGEKIT_LIVE_DRAW=" stringByAppendingString:function ?: @"draw"];
        task.arguments = [modules arrayByAddingObjectsFromArray:@[
            [kit stringByAppendingPathComponent:@"modules/live/Scene.cpp"], file(@"worker.o"), @"-O1",
            [NSString stringWithFormat:@"-DSTAGEKIT_LIVE_SOURCE=\"%@\"", absolute],
            callback,
            @"-MMD", @"-MF", file(@"scene.d"), @"-MT", @"live", @"-o", file(@"scene")
        ]];
        return task;
    }
};
} // namespace Live

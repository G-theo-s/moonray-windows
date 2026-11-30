// Copyright 2026 theo-s | Gramoria
// SPDX-License-Identifier: Apache-2.0
// Windows ChangeWatcher (the Linux version uses inotify, macOS FSEvents). Polls each watched file's
// modification time and size. That survives editors that save via a temp file + rename (the problem
// the Linux version solves by watching the directory), at the cost of polling while waiting.

#include "../ChangeWatcher.h"

#include <chrono>
#include <filesystem>
#include <mutex>
#include <thread>

namespace moonray {

class ChangeWatcherWindows : public ChangeWatcher
{
public:
    void watchFile(const std::string& filePath) override
    {
        std::lock_guard<std::mutex> lock(mLock);
        mStamps[filePath] = stamp(filePath);
    }

    bool hasChanged(std::set<std::string>* changedFiles = nullptr) override
    {
        std::lock_guard<std::mutex> lock(mLock);
        bool changed = false;
        for (auto& entry : mStamps) {
            const Stamp now = stamp(entry.first);
            if (now != entry.second) {
                entry.second = now;
                changed = true;
                if (changedFiles) changedFiles->insert(entry.first);
            }
        }
        return changed;
    }

    void waitForChange() override
    {
        while (!hasChanged()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(250));
        }
    }

private:
    struct Stamp {
        long long time = -1;
        long long size = -1;
        bool operator!=(const Stamp& o) const { return time != o.time || size != o.size; }
    };

    static Stamp stamp(const std::string& path)
    {
        Stamp s;
        std::error_code ec;
        const auto t = std::filesystem::last_write_time(path, ec);
        if (!ec) s.time = static_cast<long long>(t.time_since_epoch().count());
        const auto n = std::filesystem::file_size(path, ec);
        if (!ec) s.size = static_cast<long long>(n);
        return s;
    }

    std::map<std::string, Stamp> mStamps;
    std::mutex mLock;
};

ChangeWatcher* ChangeWatcher::CreateChangeWatcher()
{
    return new ChangeWatcherWindows();
}

} // namespace moonray

#pragma once
#include <cstddef>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#define DLOG_FMT(s) \
    [] { struct F_ { static constexpr std::string_view str() { return s; } }; return F_{}; }()

namespace dlog {
    enum class Level { Debug = 0, Info = 1, Warn = 2, Error = 3 };

    // число вхождений "{}" в строке
    constexpr std::size_t countPlaceholders(std::string_view s) {
        std::size_t count = 0;
        std::size_t i = 0;
        while (i + 1 < s.size()) {
            if (s[i] == '{' && s[i + 1] == '}') {
                ++count;
                i += 2;
            } else {
                ++i;
            }
        }
        return count;
    }

    inline const char* levelName(Level level) {
        switch (level) {
            case Level::Debug: return "DEBUG";
            case Level::Info:  return "INFO";
            case Level::Warn:  return "WARN";
            case Level::Error: return "ERROR";
        }
        return "?";
    }


    class Sink {
    public:
        virtual ~Sink() = default;
        virtual void write(Level level, const std::string& message) = 0;
    };

    class ConsoleSink : public Sink {
    public:
        void write(Level level, const std::string& message) override {
            std::cout << '[' << levelName(level) << "] " << message << '\n';
        }
    };

    class StringSink : public Sink {
    public:
        void write(Level level, const std::string& message) override {
            lines_.push_back(std::string("[") + levelName(level) + "] " + message);
        }

        const std::vector<std::string>& lines() const { return lines_; }
        void clear() { lines_.clear(); }
    private:
        std::vector<std::string> lines_;
    };


}

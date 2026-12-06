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


    class RecordBase {
    public:
        explicit RecordBase(Level level) : level_(level) {}
        virtual ~RecordBase() = default;

        Level level() const { return level_; }
        virtual std::string format() const = 0;
    private:
        Level level_;
    };

    template <typename Fmt, typename... Ts>
    class Record : public RecordBase {
    public:
        template <typename... As>
        explicit Record(Level level, As&&... as)
            : RecordBase(level), args_(std::forward<As>(as)...) {}

        std::string format() const override {
            std::ostringstream os;
            constexpr std::string_view fmt = Fmt::str();
            std::size_t pos = 0;

            auto put = [&os, &pos, fmt](const auto& value) {
                std::size_t p = fmt.find("{}", pos);
                os << fmt.substr(pos, p - pos) << value;
                pos = p + 2;
            };
            std::apply([&put](const auto&... values) { (put(values), ...); }, args_);
            (void)put;

            os << fmt.substr(pos);
            return os.str();
        }
    private:
        std::tuple<Ts...> args_;
    };


    class Logger {
    public:
        explicit Logger(std::unique_ptr<Sink> sink = std::make_unique<ConsoleSink>())
            : sink_(std::move(sink)) {}

        void setLevel(Level level) { minLevel_ = level; }
        void setSink(std::unique_ptr<Sink> sink) { sink_ = std::move(sink); }
        std::size_t pending() const { return queue_.size(); }

        template <typename Fmt, typename... Args>
        void debug(Fmt fmt, Args&&... args) {
            log(Level::Debug, fmt, std::forward<Args>(args)...);
        }

        template <typename Fmt, typename... Args>
        void info(Fmt fmt, Args&&... args) {
            log(Level::Info, fmt, std::forward<Args>(args)...);
        }

        template <typename Fmt, typename... Args>
        void warn(Fmt fmt, Args&&... args) {
            log(Level::Warn, fmt, std::forward<Args>(args)...);
        }

        template <typename Fmt, typename... Args>
        void error(Fmt fmt, Args&&... args) {
            log(Level::Error, fmt, std::forward<Args>(args)...);
        }

        void flush() {
            for (const auto& record : queue_) {
                sink_->write(record->level(), record->format());
            }
            queue_.clear();
        }
    private:
        template <typename Fmt, typename... Args>
        void log(Level level, Fmt, Args&&... args) {
            static_assert(countPlaceholders(Fmt::str()) == sizeof...(Args),
                          "number of arguments does not match number of {} in format string");

            if (static_cast<int>(level) < static_cast<int>(minLevel_)) {
                return;
            }
            queue_.push_back(std::make_unique<Record<Fmt, std::decay_t<Args>...>>(
                level, std::forward<Args>(args)...));
        }

        std::unique_ptr<Sink> sink_;
        Level minLevel_ = Level::Debug;
        std::vector<std::unique_ptr<RecordBase>> queue_;
    };


    struct log {
        static Logger& instance() {
            static Logger logger;
            return logger;
        }

        template <typename Fmt, typename... Args>
        static void debug(Fmt fmt, Args&&... args) {
            instance().debug(fmt, std::forward<Args>(args)...);
        }

        template <typename Fmt, typename... Args>
        static void info(Fmt fmt, Args&&... args) {
            instance().info(fmt, std::forward<Args>(args)...);
        }

        template <typename Fmt, typename... Args>
        static void warn(Fmt fmt, Args&&... args) {
            instance().warn(fmt, std::forward<Args>(args)...);
        }

        template <typename Fmt, typename... Args>
        static void error(Fmt fmt, Args&&... args) {
            instance().error(fmt, std::forward<Args>(args)...);
        }

        static void flush() { instance().flush(); }
    };
}

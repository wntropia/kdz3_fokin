#include <dlog/logger.hpp>
#include <iostream>
#include <memory>

static_assert(dlog::countPlaceholders("") == 0);
static_assert(dlog::countPlaceholders("x = {}") == 1);
static_assert(dlog::countPlaceholders("x = {}, y = {}") == 2);
static_assert(dlog::countPlaceholders("{ }") == 0);
static_assert(dlog::countPlaceholders("{}{}") == 2);

int main() {
    auto fmt = DLOG_FMT("x = {}, y = {}");
    std::cout << "format: " << decltype(fmt)::str() << '\n';
    std::cout << "placeholders: " << dlog::countPlaceholders(decltype(fmt)::str()) << '\n';


    std::cout << "\n=== ConsoleSink ===\n";
    std::unique_ptr<dlog::Sink> console = std::make_unique<dlog::ConsoleSink>();
    console->write(dlog::Level::Debug, "debug message");
    console->write(dlog::Level::Info, "info message");
    console->write(dlog::Level::Warn, "warn message");
    console->write(dlog::Level::Error, "error message");


    std::cout << "\n=== StringSink ===\n";
    dlog::StringSink sink;
    sink.write(dlog::Level::Info, "first");
    sink.write(dlog::Level::Error, "second");
    for (const auto& line : sink.lines()) {
        std::cout << line << '\n';
    }
    sink.clear();
    std::cout << "after clear: " << sink.lines().size() << " lines\n";
}

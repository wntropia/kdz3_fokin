#include <dlog/logger.hpp>
#include <iostream>
#include <memory>
#include <ostream>
#include <string>

// типы из раздела 8.1 для проверки копирований и перемещений
struct Counter {
    static inline int copies = 0;
    static inline int moves = 0;
    static void reset() { copies = moves = 0; }
    int value;
    bool movedFrom = false;
    explicit Counter(int v) : value(v) {}
    Counter(const Counter& o) : value(o.value) { ++copies; }
    Counter(Counter&& o) noexcept : value(o.value) { ++moves; o.movedFrom = true; }
    friend std::ostream& operator<<(std::ostream& os, const Counter& c) {
        return os << "C" << c.value;
    }
};

struct MoveOnly {
    std::unique_ptr<int> p;
    explicit MoveOnly(int v) : p(std::make_unique<int>(v)) {}
    friend std::ostream& operator<<(std::ostream& os, const MoveOnly& m) {
        return os << "M" << *m.p;
    }
};

void printCounter(const char* what) {
    std::cout << what << ": copies = " << Counter::copies
              << ", moves = " << Counter::moves << '\n';
}

int main() {
    using dlog::Level;
    using dlog::Logger;

    std::cout << "=== свой Logger ===\n";
    Logger lg;
    std::string user = "alice";
    lg.debug(DLOG_FMT("start, version {}"), 3);
    lg.info(DLOG_FMT("user {} logged in"), user);
    lg.warn(DLOG_FMT("disk usage {}%"), 93);
    lg.error(DLOG_FMT("x = {}, y = {}"), 1.5, 'z');
    lg.info(DLOG_FMT("no args"));
    std::cout << "pending before flush = " << lg.pending() << '\n';
    lg.flush();
    std::cout << "pending after flush = " << lg.pending() << '\n';


    std::cout << "\n=== setLevel(Warn) ===\n";
    lg.setLevel(Level::Warn);
    lg.debug(DLOG_FMT("debug {}"), 1);
    lg.info(DLOG_FMT("info {}"), 2);
    lg.warn(DLOG_FMT("warn {}"), 3);
    lg.error(DLOG_FMT("error {}"), 4);
    std::cout << "pending = " << lg.pending() << " (debug и info отброшены)\n";
    lg.flush();


    std::cout << "\n=== StringSink ===\n";
    auto sinkOwner = std::make_unique<dlog::StringSink>();
    dlog::StringSink* sink = sinkOwner.get();
    Logger slg(std::move(sinkOwner));
    slg.info(DLOG_FMT("a = {}, b = {}"), 1, "two");
    slg.warn(DLOG_FMT("literal"));
    slg.flush();
    for (const auto& line : sink->lines()) {
        std::cout << line << '\n';
    }


    std::cout << "\n=== копирования и перемещения ===\n";
    Logger clg(std::make_unique<dlog::StringSink>());

    Counter c(1);
    Counter::reset();
    clg.info(DLOG_FMT("{}"), c);
    printCounter("lvalue Counter c");
    std::cout << "c.movedFrom = " << std::boolalpha << c.movedFrom << '\n';

    const Counter cc(2);
    Counter::reset();
    clg.info(DLOG_FMT("{}"), cc);
    printCounter("const Counter cc");

    Counter::reset();
    clg.info(DLOG_FMT("{}"), Counter(3));
    printCounter("rvalue Counter(3)");

    clg.setLevel(Level::Error);
    Counter::reset();
    clg.info(DLOG_FMT("{}"), c);
    printCounter("отфильтрованный info(c)");

    clg.info(DLOG_FMT("{}"), MoveOnly(7));
    clg.error(DLOG_FMT("{}"), MoveOnly(7));
    std::cout << "MoveOnly компилируется, pending = " << clg.pending() << '\n';
    clg.flush();



    // не скомпилируется:
    // lg.info(DLOG_FMT("x = {}, y = {}"), 1);
}

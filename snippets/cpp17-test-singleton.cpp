// @desc: C++17 Meyers' Singleton Logger example
// @created: 2026-12-04
// @std: c++17

#include "../include/tc.hpp"
#include <fstream>
#include <string>
#include <string_view>
#include <type_traits>

// Thread-safe Meyers' Singleton managing a single log file stream.
class Logger {
 public:
  // Returns the unique Logger instance (lazy-initialized on first call).
  static Logger &instance() {
    // C++11+ guarantees thread-safe initialization of function-local statics
    // and automatic destruction at program exit.
    static Logger inst;
    return inst;
  }

  // Delete copy and move operations (public for clearer compiler diagnostics)
  // to prevent creating or transferring a second instance.
  Logger(const Logger &) = delete;
  Logger &operator=(const Logger &) = delete;
  Logger(Logger &&) = delete;
  Logger &operator=(Logger &&) = delete;

  // Opens (or reopens) the target log file, truncating any previous contents.
  bool openLogFile(const std::string &logFile) {
    if (file_.is_open()) {
      file_.close();
    }
    file_.open(logFile, std::ios::out | std::ios::trunc);
    return file_.is_open();
  }

  // Appends a single line to the log file if it is currently open.
  void writeToLogFile(std::string_view message) {
    if (!file_.is_open()) {
      return;
    }
    file_ << message << '\n';
  }

  // Explicitly flushes and closes the log file if open.
  bool closeLogFile() {
    if (file_.is_open()) {
      file_.close();
    }
    return !file_.is_open();
  }

 private:
  // Private constructor and destructor prevent direct instantiation or deletion.
  Logger() = default;
  ~Logger() = default;  // RAII closes file_ automatically on shutdown if still open.

  std::ofstream file_;
};

int main() {
  tc::section("singleton identity & non-copyable");
  Logger &logger = Logger::instance();

  // Verify every call returns the exact same object and copies/moves are disabled.
  TC_CHECK(&logger == &Logger::instance());
  TC_CHECK(!std::is_copy_constructible_v<Logger>);
  TC_CHECK(!std::is_copy_assignable_v<Logger>);
  TC_CHECK(!std::is_move_constructible_v<Logger>);
  TC_CHECK(!std::is_move_assignable_v<Logger>);

  tc::section("logger file operations");
  // CWD for snippets is data/<snippet-name>/; out/ is gitignored.
  const std::string logPath = "out/app.log";
  TC_CHECK(logger.openLogFile(logPath));

  // Both the cached reference and Logger::instance() write to the same stream.
  logger.writeToLogFile("hello singleton");
  Logger::instance().writeToLogFile("second line from anywhere");
  TC_CHECK(logger.closeLogFile());

  // Read back the log file to confirm both lines were persisted.
  std::ifstream logInput(logPath);
  TC_CHECK(logInput.is_open());
  std::string line1;
  std::string line2;
  TC_CHECK(static_cast<bool>(std::getline(logInput, line1)));
  TC_CHECK(static_cast<bool>(std::getline(logInput, line2)));
  TC_CHECK_EQ(line1, std::string("hello singleton"));
  TC_CHECK_EQ(line2, std::string("second line from anywhere"));

  return tc::summary();
}

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <map>
#include <string>
#include <variant>
#include <vector>

namespace fs = std::filesystem;

struct FailedToCompile {
	std::string command;
	std::string output;
};

struct TestOk {};

struct TestFailed {
	int status_code;
	std::string stderr_content;
};

using SingleTestReport = std::variant<TestOk, TestFailed>;

struct RanTests {
	std::map<std::string, SingleTestReport> test_results;
};

using TestReport = std::variant<FailedToCompile, RanTests>;

auto compile_and_run_file(fs::path const& path) -> TestReport;
auto gather_test_files() -> std::vector<fs::path>;
auto show_reports(std::map<fs::path, TestReport> const& reports) -> void;

auto main() -> int {

	auto test_reports = std::map<fs::path, TestReport>();

	auto test_files = gather_test_files();

	for (auto const& test_file : test_files) {
		test_reports[test_file] = compile_and_run_file(test_file);
	}

	show_reports(test_reports);
}

auto compile_and_run_file(fs::path const& path) -> TestReport {
	return FailedToCompile{"fakecommand", "fakeoutput"};
}

auto gather_test_files() -> std::vector<fs::path> {
	std::vector<fs::path> result;

	fs::path root = ".";
	for (auto const& f : fs::recursive_directory_iterator(root)) {
		if (!f.is_regular_file())
			continue;
		auto ext = f.path().extension();
		if (ext != ".cpp")
			continue;
		auto stem = f.path().stem().string();
		if (!stem.starts_with("test_"))
			continue;
		result.push_back(f.path());
	}

	return result;
}

auto show_single_summary(std::string const&, TestReport const&) -> void;
auto show_single_report(std::string const&, TestReport const&) -> void;

auto show_reports(std::map<fs::path, TestReport> const& reports) -> void {
	for (auto const& [path, report] : reports) {
		show_single_summary(path, report);
	}
	std::cout << "\n";

	for (auto const& [path, report] : reports) {
		show_single_report(path, report);
	}
}

auto show_single_summary(std::string const& path,
                         FailedToCompile const& report) {
	std::cout << "C";
}

auto show_single_summary(std::string const& path, RanTests const& report) {
	int const PASS = 0;
	int const ASSERTION = 1;
	int const OTHER = 2;
	int worst_status = PASS;
	for (auto const& [test_name, test_report] : report.test_results) {
		int status = PASS;
		if (std::holds_alternative<TestOk>(test_report)) {
			status = PASS;
		} else if (std::holds_alternative<TestFailed>(test_report)) {
			auto const& test_report_ = std::get<TestFailed>(test_report);
			if (test_report_.status_code == 134) { // Linux-specific
				status = ASSERTION;
			} else {
				status = OTHER;
			}
		}
		worst_status = std::max(worst_status, status);
	}
	// TODO: add colors?
	std::cout << ".ER"[worst_status];
}

auto show_single_summary(std::string const& path, TestReport const& report)
	-> void {
	std::visit([&](auto const& report_) { show_single_summary(path, report_); },
	           report);
}

auto show_single_report(std::string const& path, FailedToCompile const& report)
	-> void {
	// TODO extract test name
	std::cout << "COMPILATION ERROR " << path << "\n";
	std::cout << "  command: " << report.command << "\n";
	std::cout << "  output:\n" << report.output << "\n";
}

auto show_single_report(std::string const& path, RanTests const& report)
	-> void {}

auto show_single_report(std::string const& path, TestReport const& report)
	-> void {
	std::visit([&](auto const& report_) { show_single_report(path, report_); },
	           report);
}

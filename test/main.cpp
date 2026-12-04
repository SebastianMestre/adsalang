#include <algorithm>
#include <filesystem>
#include <iostream>
#include <map>
#include <string>
#include <variant>
#include <vector>

#include <dlfcn.h>
#include <sys/wait.h>
#include <unistd.h>

/*

Contributor:
This code freaking sucks but it appears to get the job done
You are welcome to refactor it if you want

Wanted features:
- Add a timeout on each test -- we want to stop tests that take too long as
  those are probably just infinite loops -- also as a good practice, tests
  should be fast!
- Right now things that raise exceptions just fail to link if they are not
  compiled with -fPIC? look into this. I had to add -fPIC in the Makefile which
  was not originally intended
- asan support

Some details:

This function finds each test_*.cpp file under the test/ file tree, compiles it
to a shared library and runs each test in it.

Test functions are declared using the TEST(NAME) macro. For example:

TEST(addition_has_zero_identity) {
    assert(add(0, 0) == 0);
    assert(add(5, 0) == 5);
    assert(add(0, 7) == 7);
}

Original idea was to just have TEST() generate names with a special prefix and
then fishing those out of the shared lib headers, but i found parsing ELF
headers too annoying and so googled and came up with this workaround:

The TEST() macro generates:
- a function with __attribute__((constructor)) that calls
  register_test(__FILE__, "NAME") plus,
- the signature for an extern "C" function named NAME where the user writes
  their test

FYI __attribute__((constructor)) are functions that run as soon as the shared
library is loaded.

register_test(file, name) just stores those pairs in a map, that we can later
traverse and use to look up the symbols in the .so

Each compiler invocation and test is ran in a separate process using fork and
pipes to capture stderr. It's a bit clunky but it works.

*/

std::map<std::string, std::vector<std::string>> test_names;
extern "C" void register_test(char const* file, char const* symbol) {
	test_names[file].emplace_back(symbol);
}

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

auto do_fork(auto fn) -> int {
	int pid = fork();
	if (pid < 0) {
		throw std::runtime_error("fork failed");
	}

	if (pid == 0) {
		try {
			fn();
			_exit(0);
		} catch (std::exception& e) {
			std::cerr << e.what() << "\n";
			_exit(127);
		} catch (...) {
			std::cerr << "function raised nonstandard exception\n";
			_exit(127);
		}
	} else {
		return pid;
	}
}

auto compile_and_run_file(fs::path const& cpp_path) -> TestReport {

	// run compiler
	// i guess that'd be fork() and then exec()

	auto so_path = cpp_path;
	so_path.replace_extension(".so");

	std::vector<std::string> args;
	args.push_back("clang++");
	args.push_back("-std=c++20");
	args.push_back("-shared");
	args.push_back("-fPIC");
	args.push_back("-include");
	args.push_back("libtest.hpp");
	args.push_back("-I");
	args.push_back("../src");
	args.push_back("-o");
	args.push_back(so_path);
	args.push_back(cpp_path);
	args.push_back("../bin/libasdalang.a");

	int pipefd[2];
	if (pipe(pipefd) == -1) {
		throw std::runtime_error("pipe failed");
	}

	auto const pid = do_fork([&] {
		close(pipefd[0]);
		dup2(pipefd[1], 2); // redirect stderr into the fifo

		std::vector<char*> pointers;
		for (auto& s : args) {
			pointers.push_back(s.data());
		}
		pointers.push_back(nullptr);

		execvp("clang++", pointers.data());
		_exit(127);
	});

	close(pipefd[1]);

	std::string stderr_content;
	auto buf = std::array<char, 1024>();
	auto n_read = ssize_t(0);
	while ((n_read = read(pipefd[0], buf.data(), buf.size())) > 0) {
		stderr_content.insert(
			std::end(stderr_content),
			std::begin(buf),
			std::begin(buf) + n_read);
	}

	close(pipefd[0]);

	auto status = 0;
	if (waitpid(pid, &status, 0) < 0)
		throw std::runtime_error("waitpid failed");
	else if (WIFEXITED(status))
		status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		status = 128 + WTERMSIG(status);
	else
		throw std::runtime_error("child did not exit");

	if (status != 0) {
		std::string command;
		for (auto const& piece : args) {
			command += " ";
			command += piece;
		}
		return FailedToCompile{std::move(command), std::move(stderr_content)};
	}

	void* handle = dlopen(so_path.c_str(), RTLD_NOW | RTLD_LOCAL);
	if (!handle) {
		fprintf(stderr, "%s\n", dlerror());
		throw std::runtime_error("dlopen failed");
	}

	dlclose(handle);

	std::map<std::string, SingleTestReport> result;

	// copy the name list because dlopen in the child process would re-register
	// the symbols, potentially causing iterator invalidation inside the loop
	auto names = test_names[cpp_path];
	for (auto v : names) {

		int pipefd2[2];
		if (pipe(pipefd2) == -1) {
			// maybe print an error?
			return RanTests{std::move(result)};
		}

		int pid = do_fork([&] {
			close(pipefd2[0]);
			dup2(pipefd2[1], 2);
			void* so_handle = dlopen(so_path.c_str(), RTLD_LAZY | RTLD_LOCAL);
			void* fn_handle = dlsym(so_handle, v.c_str());
			void (*fn)();
			*(void**)&fn = fn_handle;
			fn();
			_exit(0);
		});

		close(pipefd2[1]);
		// wait for child exit status, capture stderr, push single
		// report to result

		std::string stderr_content;
		auto buf = std::array<char, 1024>();
		auto n_read = ssize_t(0);
		while ((n_read = read(pipefd2[0], buf.data(), buf.size())) > 0) {
			stderr_content.insert(
				std::end(stderr_content),
				std::begin(buf),
				std::begin(buf) + n_read);
		}

		close(pipefd2[0]);

		auto status = 0;
		if (waitpid(pid, &status, 0) < 0)
			throw std::runtime_error("waitpid failed");
		else if (WIFEXITED(status))
			status = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			status = 128 + WTERMSIG(status);
		else
			throw std::runtime_error("child did not exit");

		if (status == 0) {
			result[v] = TestOk{};
		} else {
			result[v] = TestFailed{status, std::move(stderr_content)};
		}
	}

	return RanTests{std::move(result)};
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
auto show_single_report(fs::path const&, TestReport const&) -> void;

auto show_reports(std::map<fs::path, TestReport> const& reports) -> void {
	for (auto const& [path, report] : reports) {
		show_single_summary(path, report);
	}
	std::cout << "\n";

	for (auto const& [path, report] : reports) {
		show_single_report(path, report);
	}

	int tests_ran = 0;
	int tests_passed = 0;

	for (auto const& [path, report] : reports) {
		if (!std::holds_alternative<RanTests>(report)) {
			continue;
		}

		auto const& report_ = std::get<RanTests>(report);

		tests_ran += int(report_.test_results.size());

		for (auto const& [_, result] : report_.test_results) {
			if (std::holds_alternative<TestOk>(result)) {
				tests_passed += 1;
			}
		}
	}

	std::cout << "Passed [" << tests_passed << " / " << tests_ran << "]\n";
}

auto show_single_summary(
	[[maybe_unused]] std::string const& path,
	[[maybe_unused]] FailedToCompile const& report) {
	std::cout << "C";
}

auto show_single_summary(
	[[maybe_unused]] std::string const& path, RanTests const& report) {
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
	std::visit(
		[&](auto const& report_) { show_single_summary(path, report_); },
		report);
}

auto show_single_report(fs::path const& path, FailedToCompile const& report)
	-> void {
	// TODO extract test name
	std::cout << "COMPILATION ERROR " << path << "\n";
	std::cout << "  command: " << report.command << "\n";
	std::cout << "  output:\n" << report.output << "\n";
}

auto show_single_report(fs::path const& path, RanTests const& report) -> void {
	bool any_fail = false;
	for (auto const& [k, v] : report.test_results) {
		if (std::holds_alternative<TestFailed>(v)) {
			any_fail = true;
		}
	}

	if (!any_fail) {
		return;
	}

	std::cout << "==== Failures in file " << path << " ====\n";

	for (auto const& [k, v] : report.test_results) {
		if (std::holds_alternative<TestFailed>(v)) {
			auto const& v_ = std::get<TestFailed>(v);
			std::cout << "- FAIL " << k;
			if (v_.status_code != 134) {
				std::cout << " " << "(status:" << v_.status_code << ")";
			}
			std::cout << "\n";
			std::cout << v_.stderr_content << "\n";
		}
	}
}

auto show_single_report(fs::path const& path, TestReport const& report)
	-> void {
	std::visit(
		[&](auto const& report_) { show_single_report(path, report_); },
		report);
}

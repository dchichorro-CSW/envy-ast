/*
********************************************************************************
* Name: platform_posix.cpp
* Description: The POSIX (Linux) implementation of platform.hpp.
*
* Comment: CMake compiles this file on every platform that is not Windows, so it
*          needs no '#ifdef' of its own.
********************************************************************************
*/

#include "platform.hpp"

#include <csetjmp>
#include <csignal>
#include <cstdlib>
#include <ctime>

#include <mutex>
#include <system_error>
#include <vector>

#include <unistd.h>

namespace envy_ast
{
    std::filesystem::path executable_path()
    {
        std::error_code error;
        std::filesystem::path path = std::filesystem::read_symlink("/proc/self/exe", error);

        return error ? std::filesystem::path() : path;
    }

    namespace
    {
        /*
         *   The SEH __try/__except of the Windows build, done with signals: a
         *   fault inside run_guarded jumps back to it on the faulting thread.
         *   Units are analysed on several threads at once, so the jump target is
         *   per thread; a fault on a thread that is not inside run_guarded gets
         *   the default action, as it would without this file.
         */
        thread_local sigjmp_buf* guard_target = nullptr;
        thread_local int         guard_signal = 0;

        constexpr int guarded_signals[] = {SIGSEGV, SIGBUS, SIGFPE, SIGILL};

        void on_fault(int signal_number)
        {
            if (guard_target == nullptr)
            {
                static_cast<void>(std::signal(signal_number, SIG_DFL));
                static_cast<void>(std::raise(signal_number));
                return;
            }

            guard_signal = signal_number;
            siglongjmp(*guard_target, 1);
        }

        void install_handlers()
        {
            static std::once_flag once;

            std::call_once(once, [] {
                struct sigaction action{};
                action.sa_handler = on_fault;
                // SA_ONSTACK: a stack overflow (deep recursion in Clang) can only be
                // caught on a stack of its own.
                action.sa_flags = SA_ONSTACK | SA_NODEFER;
                sigemptyset(&action.sa_mask);

                for (const int signal_number : guarded_signals)
                {
                    static_cast<void>(sigaction(signal_number, &action, nullptr));
                }
            });
        }

        void ensure_alternate_stack()
        {
            thread_local std::vector<char> stack;

            if (!stack.empty())
            {
                return;
            }

            stack.resize(static_cast<std::size_t>(SIGSTKSZ) * 16U);

            stack_t alternate{};
            alternate.ss_sp   = stack.data();
            alternate.ss_size = stack.size();
            static_cast<void>(sigaltstack(&alternate, nullptr));
        }
    } // namespace

    bool run_guarded(const std::function<void()>& work, uint32_t& fault)
    {
        fault = 0U;

        install_handlers();
        ensure_alternate_stack();

        sigjmp_buf  target;
        sigjmp_buf* const outer = guard_target;

        if (sigsetjmp(target, 1) != 0)
        {
            guard_target = outer;
            fault        = static_cast<uint32_t>(guard_signal);
            return false;
        }

        guard_target = &target;
        work();
        guard_target = outer;

        return true;
    }

    bool local_date(uint32_t& year, uint32_t& month, uint32_t& day)
    {
        year  = 0U;
        month = 0U;
        day   = 0U;

        const std::time_t now = std::time(nullptr);
        std::tm           local{};

        if ((now == static_cast<std::time_t>(-1)) || (localtime_r(&now, &local) == nullptr))
        {
            return false;
        }

        year  = static_cast<uint32_t>(local.tm_year + 1900);
        month = static_cast<uint32_t>(local.tm_mon + 1);
        day   = static_cast<uint32_t>(local.tm_mday);

        return true;
    }

    bool process_code_page_is_utf8()
    {
        // Narrow strings on Linux are bytes passed through unchanged; nothing is converted.
        return true;
    }

    std::filesystem::path::string_type name_key(const std::filesystem::path& path)
    {
        // Linux filesystems are case-sensitive: the spelling is the key.
        return path.native();
    }

    void restore_text_stdout()
    {
        // POSIX does not translate line ends: nothing to restore.
    }
} // namespace envy_ast

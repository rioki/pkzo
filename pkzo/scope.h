// scope helpers
// Copyright 2025 Sean Farrell
//
// This program is free software. It comes without any warranty, to
// the extent permitted by applicable law. You can redistribute it
// and/or modify it under the terms of the Do What The Fuck You Want
// To Public License, Version 2, as published by Sam Hocevar. See
// http://www.wtfpl.net/ for more details.

#pragma once

#include <exception>
#include <utility>

namespace scope
{
    //! Invokes a callable when leaving scope unless released.
    //!
    //! @tparam EF The exit callable type.
    template <class EF>
    class scope_exit
    {
    public:
        //! Creates a scope guard.
        //!
        //! @param fn The callable to invoke on destruction.
        scope_exit(EF&& fn) noexcept
        : exitfun(std::move(fn)) {}

        //! Move-constructs a scope guard.
        //!
        //! @param other The guard to move from.
        scope_exit(scope_exit&& other) noexcept
        : exitfun(std::move(other.exitfun)), active(other.active)
        {
            other.release();
        }

        //! Destroys the guard and invokes the callable if active.
        ~scope_exit()
        {
            if (active)
            {
                exitfun();
            }
        }

        //! Releases the guard without invoking the callable.
        void release() noexcept
        {
            active = false;
        }

    private:
        EF exitfun;
        bool active = true;

        scope_exit(const scope_exit&) = delete;
        scope_exit& operator = (const scope_exit&) = delete;
    };

    //! Invokes a callable when leaving scope during exception unwinding.
    //!
    //! @tparam EF The failure callable type.
    template <class EF>
    class scope_fail
    {
    public:

        //! Creates a failure scope guard.
        //!
        //! @param fn The callable to invoke on failure.
        explicit scope_fail(EF&& fn) noexcept
        : exitfun(std::move(fn)), exception_count(std::uncaught_exceptions()) {}

        //! Move-constructs a failure scope guard.
        //!
        //! @param other The guard to move from.
        scope_fail(scope_fail&& other) noexcept
        : exitfun(std::move(other.exitfun)), active(other.active), exception_count(other.exception_count)
        {
            other.release();
        }

        //! Destroys the guard and invokes the callable if unwinding through an exception.
        ~scope_fail()
        {
            if (active && std::uncaught_exceptions() > exception_count)
            {
                exitfun();
            }
        }

        //! Releases the guard without invoking the callable.
        void release() noexcept
        {
            active = false;
        }

    private:
        EF   exitfun;
        bool active = true;
        int  exception_count;

        scope_fail(const scope_fail&)            = delete;
        scope_fail& operator=(const scope_fail&) = delete;
    };

    //! Invokes a callable when leaving scope without a new exception.
    //!
    //! @tparam EF The success callable type.
    template <class EF>
    class scope_success
    {
    public:

        //! Creates a success scope guard.
        //!
        //! @param fn The callable to invoke on success.
        explicit scope_success(EF&& fn) noexcept
        : exitfun(std::move(fn)), exception_count(std::uncaught_exceptions()) {}

        //! Move-constructs a success scope guard.
        //!
        //! @param other The guard to move from.
        scope_success(scope_success&& other) noexcept
        : exitfun(std::move(other.exitfun)), active(other.active), exception_count(other.exception_count)
        {
            other.release();
        }

        //! Destroys the guard and invokes the callable if no new exception is active.
        ~scope_success()
        {
            if (active && std::uncaught_exceptions() <= exception_count)
            {
                exitfun();
            }
        }

        //! Releases the guard without invoking the callable.
        void release() noexcept
        {
            active = false;
        }

    private:
        EF   exitfun;
        bool active = true;
        int  exception_count;

        scope_success(const scope_success&)            = delete;
        scope_success& operator=(const scope_success&) = delete;
    };
}

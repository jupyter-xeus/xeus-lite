/***************************************************************************
* Copyright (c) 2026, QuantStack                                           *
*                                                                          *
* Distributed under the terms of the BSD 3-Clause License.                 *
*                                                                          *
* The full license is in the file LICENSE, distributed with this software. *
****************************************************************************/

#ifndef XEUS_LITE_EMSCRIPTEN_DEBUGGER_HPP
#define XEUS_LITE_EMSCRIPTEN_DEBUGGER_HPP

#include <string>

#include "xeus/xdebugger.hpp"
#include "xeus/xeus_context.hpp"
#include "xeus/xkernel_configuration.hpp"
#include "xdap_event_manager_emscripten.hpp"

namespace xeus
{
    class xserver_emscripten;

    // Base class of the debuggers of kernels running in JupyterLite. It has
    // the same interface as xdebugger_zmq, so that a kernel can use one or the
    // other depending on the platform; process_control_message is specific to
    // this one, since the kernel runs on a single thread.
    class xdebugger_emscripten : public xdebugger
    {
    public:

        virtual ~xdebugger_emscripten();

    protected:

        // context must be the one of the kernel (an xemscripten_context, see
        // make_xkernel), from which its server has been built.
        xdebugger_emscripten(
            xcontext& context,
            const xkernel_configuration& config,
            std::string user_name,
            std::string session_id
        );

        void start_impl();
        void stop_impl();

        // To call while the kernel is stopped in user code (e.g. at a
        // breakpoint), when nothing else can run: blocks until the next
        // control message arrives (self.get_control_message, provided by
        // jupyterlite-xeus) and has the kernel process it, as if it had
        // arrived while the kernel was idle; debug_request messages come
        // back to this debugger through process_request. Returns false if
        // no message will ever come (e.g. the kernel is shutting down).
        bool process_control_message();

    private:

        xdap_event_manager_emscripten m_event_manager;
        xserver_emscripten* p_server;
    };
}

#endif

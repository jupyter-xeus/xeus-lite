/***************************************************************************
* Copyright (c) 2026, QuantStack                                           *
*                                                                          *
* Distributed under the terms of the BSD 3-Clause License.                 *
*                                                                          *
* The full license is in the file LICENSE, distributed with this software. *
****************************************************************************/

#include <iostream>
#include <stdexcept>

#include <emscripten/val.h>

#include "xeus-lite/xdebugger_emscripten.hpp"
#include "xeus-lite/xserver_emscripten.hpp"

namespace xeus
{

    xdebugger_emscripten::xdebugger_emscripten(
        xcontext& context,
        const xkernel_configuration& /*config*/,
        std::string user_name,
        std::string session_id
    )
        : m_event_manager(std::move(user_name), std::move(session_id))
        , p_server(get_emscripten_server(context))
    {
        xdebugger::register_event_manager(m_event_manager);
    }

    xdebugger_emscripten::~xdebugger_emscripten()
    {
    }

    void xdebugger_emscripten::start_impl()
    {
    }

    void xdebugger_emscripten::stop_impl()
    {
        m_event_manager.reset();
    }

    bool xdebugger_emscripten::process_control_message()
    {
        if (p_server == nullptr)
        {
            std::cerr << "ERROR: the debugger has no server to process control messages" << std::endl;
            return false;
        }
        // Synchronous from the point of view of the kernel, like get_stdin.
        emscripten::val message = emscripten::val::global("self").call<emscripten::val>("get_control_message");
        if (message.isNull() || message.isUndefined() || message.hasOwnProperty("error"))
        {
            return false;
        }
        message.set("channel", emscripten::val("control"));
        try
        {
            p_server->js_notify_listener(std::move(message));
        }
        catch (std::exception& e)
        {
            std::cerr << "ERROR: could not process control message: " << e.what() << std::endl;
        }
        return true;
    }
}

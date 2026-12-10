/***************************************************************************
* Copyright (c) 2016, QuantStack                                           *
*                                                                          *
* Distributed under the terms of the BSD 3-Clause License.                 *
*                                                                          *
* The full license is in the file LICENSE, distributed with this software. *
****************************************************************************/

#include <emscripten.h>
#include "xeus-lite/xdap_event_manager_emscripten.hpp"
#include "xeus-lite/xembind.hpp"

namespace xeus
{
    xdap_event_manager_emscripten::xdap_event_manager_emscripten(
        std::string user_name,
        std::string session_id
    )
        : m_user_name(std::move(user_name))
        , m_session_id(std::move(session_id))
    {
    }

    void xdap_event_manager_emscripten::post_event_impl(nl::json event, nl::json parent_header)
    {
        xdap_event_manager::handle_event(event, parent_header);
        publish_event(std::move(event), std::move(parent_header));
    }

    void xdap_event_manager_emscripten::publish_event(nl::json event, nl::json parent_header)
    {
        nl::json header = xeus::make_header("debug_event", m_user_name, m_session_id);
        xeus::xpub_message msg("debug_event",
                                std::move(header),
                                std::move(parent_header),
                                nl::json::object(),
                                std::move(event),
                                xeus::buffer_sequence());

        auto message = js_message_from_xmessage(msg, true);
        message.set("channel", emscripten::val("iopub"));
        emscripten::val::global("self").call<void>("postMessage", message); 
    }

    void xdap_event_manager_emscripten::reset()
    {
        xdap_event_manager::clear();
    }
}

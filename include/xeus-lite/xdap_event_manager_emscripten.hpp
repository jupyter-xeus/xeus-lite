/***************************************************************************
* Copyright (c) 2016, QuantStack                                           *
*                                                                          *
* Distributed under the terms of the BSD 3-Clause License.                 *
*                                                                          *
* The full license is in the file LICENSE, distributed with this software. *
****************************************************************************/

#ifndef XEUS_LITE_EMSCRIPTEN_DAP_EVENT_MANAGER_HPP
#define XEUS_LITE_EMSCRIPTEN_DAP_EVENT_MANAGER_HPP

#include <string>

#include "xeus/xdap_event_manager.hpp"

namespace nl = nlohmann;

namespace xeus
{
    class xdap_event_manager_emscripten : public xdap_event_manager
    {
    public:

        xdap_event_manager_emscripten(
            std::string user_name,
            std::string session_id
        );
        ~xdap_event_manager_emscripten() = default;

        void reset();

    private:

        void post_event_impl(nl::json event, nl::json parent_header) override;
        void publish_event(nl::json event, nl::json parent_header) override;

        std::string m_user_name;
        std::string m_session_id;
    };
}

#endif

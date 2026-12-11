#pragma once

#include "Engine/Core/Core.h"

namespace Copper {

    template<typename Payload> class Event {

    public:
        inline void Call(const Payload* data) const { operator()(data); }
        inline void Clear() { m_callbacks.clear(); }

        inline bool operator()(const Payload* data) const {

            for (const auto callback : m_callbacks) {

                if (!callback(data)) continue;
                return false;

            }

            return true;

        }
        inline Event& operator+=(std::function<bool(const Payload*)> callback) {

            m_callbacks.push_back(callback);
            return *this;

        }

    private:
        std::vector<std::function<bool(const Payload*)>> m_callbacks;

    };

}

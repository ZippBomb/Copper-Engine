#pragma once

#include "Engine/Core/Core.h"

#define BindEventFunc(func) std::bind(&func, this, std::placeholders::_1)

namespace Copper {

    template<typename T> class Event {

    public:
        Event() = default;

        inline void Call() const { (*this)(); }
        inline void Clear() { m_callbacks.clear(); }

        inline Event& operator+=(std::function<bool(const T*)> func) {

            CUP_FUNCTION();

            m_callbacks.push_back(func);
            return *this;

        }
        inline bool operator()(const T* data) const {

            CUP_FUNCTION();

            for (int i = 0; i < m_callbacks.size(); i++) {

                if (m_callbacks[i](data)) continue;
                return false;

            }

            return true;

        }

    private:
        std::vector<std::function<bool(const T*)>> m_callbacks;

    };

}

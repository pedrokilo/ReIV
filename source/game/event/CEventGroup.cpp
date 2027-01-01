#include "CEventGroup.h"

namespace reiv { namespace game {
using namespace abi;

namespace {
constexpr std::uint32_t kCapacity = 16;

template <class R, class... A>
R Virtual(void* object, unsigned offset, A... arguments) {
    return reinterpret_cast<R(__thiscall*)(void*, A...)>(Slot(object, offset / 4))(object, arguments...);
}

// El número y las entradas se releen tras cada llamada: un evento puede modificar el grupo.
std::int32_t Count(const void* self) { return static_cast<std::int32_t>(Read32(self, 8)); }
void* Event(const void* self, std::int32_t i) { return Pointer(Read32(self, 0x0C + i * 4)); }
void SetEvent(void* self, std::int32_t i, void* event) { Write32(self, 0x0C + i * 4, Address(event)); }
std::uint32_t Type(void* event) { return Virtual<std::uint32_t>(event, 0x04); }
std::int32_t Priority(void* event) { return Virtual<std::int32_t>(event, 0x08); }
void Delete(void* event) { Virtual<void>(event, 0x00, std::uint32_t{1}); }
void* Task(void* event) { return Pointer(Read32(event, 0x10)); }
}

void* CEventGroup::Construct(void* self, void* ped, const CEventGroupDependencies& deps) {
    Write32(self, 0, deps.vtable00D90084);
    Write32(self, 4, Address(ped));
    Write32(self, 8, 0);
    for (std::uint32_t i = 0; i < kCapacity; ++i) Write32(self, 0x0C + i * 4, 0);
    return self;
}

void CEventGroup::Flush(void* self, std::uint8_t keepScriptCommand) {
    void* kept = nullptr;
    if (keepScriptCommand) {
        for (std::int32_t i = 0; i < Count(self); ++i) {
            void* const event = Event(self, i);
            if (Type(event) != 0x20) continue;
            void* const task = Task(event);
            if (task && Virtual<std::uint32_t>(task, 0x0C) == 0xF3) {
                kept = Event(self, i);
                SetEvent(self, i, nullptr);
                break;
            }
        }
    }
    for (std::int32_t i = 0; i < Count(self); ++i) {
        void* const event = Event(self, i);
        if (event) {
            Delete(event);
            SetEvent(self, i, nullptr);
        }
    }
    Write32(self, 8, 0);
    if (kept) {
        SetEvent(self, 0, kept);
        Write32(self, 8, 1);
    }
}

void CEventGroup::Remove(void* self, void* event) {
    if (!event) return;
    for (std::int32_t i = 0, count = Count(self); i < count; ++i) {
        if (Event(self, i) == event) {
            SetEvent(self, i, nullptr);
            Delete(event);
            return;
        }
    }
}

bool CEventGroup::HasEventOfSameType(const void* self, const void* event) {
    if (!event) return true;
    for (std::int32_t i = 0; i < Count(self); ++i) {
        const std::uint32_t type = Type(Event(self, i));
        if (Type(const_cast<void*>(event)) == type) return true;
    }
    return false;
}

bool CEventGroup::HasEventMatching(const void* self, void* event) {
    for (std::int32_t i = 0; i < Count(self); ++i) {
        void* const other = Event(self, i);
        if (other && other != event && Virtual<std::uint8_t>(other, 0x38, event)) return true;
    }
    return false;
}

void* CEventGroup::GetEventOfType(const void* self, std::uint32_t type) {
    for (std::int32_t i = 0; i < Count(self); ++i)
        if (Type(Event(self, i)) == type) return Event(self, i);
    return nullptr;
}

void CEventGroup::RemoveEventsOfType(void* self, std::uint32_t type) {
    for (std::int32_t i = 0; i < Count(self); ++i) {
        if (Type(Event(self, i)) != type) continue;
        void* const event = Event(self, i);
        if (event) Delete(event);
        SetEvent(self, i, nullptr);
    }
}

bool CEventGroup::Contains(const void* self, const void* event) {
    for (std::int32_t i = 0, count = Count(self); i < count; ++i)
        if (Event(self, i) == event) return true;
    return false;
}

void CEventGroup::TickEvents(void* self) {
    for (std::int32_t i = 0; i < Count(self); ++i) {
        void* const event = Event(self, i);
        Write32(event, 4, Read32(event, 4) + 1);
    }
}

void CEventGroup::Reorganise(void* self) {
    void* events[kCapacity];
    std::int32_t found = 0;
    for (std::int32_t i = 0; i < Count(self); ++i) {
        void* const event = Event(self, i);
        if (event) {
            events[found++] = event;
            SetEvent(self, i, nullptr);
        }
    }
    Write32(self, 8, static_cast<std::uint32_t>(found));
    for (std::int32_t i = 0; i < Count(self); ++i) SetEvent(self, i, events[i]);
}

void CEventGroup::RemoveInvalidEvents(void* self, std::uint8_t onlyScriptCommands) {
    for (std::int32_t i = 0; i < Count(self); ++i) {
        void* const event = Event(self, i);
        if (!event) continue;
        if (Virtual<std::uint8_t>(event, 0x44, Pointer(Read32(self, 4)))) {
            if (!onlyScriptCommands || Type(event) == 0x20) continue;
        }
        Delete(event);
        SetEvent(self, i, nullptr);
    }
}

void* CEventGroup::GetLowestPriorityEvent(const void* self) {
    void* result = nullptr;
    std::int32_t lowest = 0x69;
    for (std::int32_t i = 0; i < Count(self); ++i) {
        void* const event = Event(self, i);
        const std::int32_t priority = Priority(event);
        if (Type(event) != 0x20 && priority <= lowest) {
            lowest = priority;
            result = event;
        }
    }
    return result;
}

void* CEventGroup::GetHighestPriorityEvent(void* self, const CEventGroupDependencies& deps) {
    void* result = nullptr;
    std::int32_t highest = -1;
    for (std::int32_t i = 0; i < Count(self); ++i) {
        void* const candidate = Event(self, i);
        const std::int32_t priority = Priority(candidate);
        const bool script = Type(candidate) == 0x20;
        if (script && priority <= highest) continue;
        void* const ped = Pointer(Read32(self, 4));
        const std::uint8_t first = Virtual<std::uint8_t>(Event(self, i), 0x14, ped);
        // Con menos prioridad la llamada se hace igualmente y se ignora su resultado.
        if (!script && priority < highest) continue;
        if (first && Virtual<std::uint8_t>(Event(self, i), 0x44, Pointer(Read32(self, 4)))
            && deps.accepts009164C0(Event(self, i), nullptr, Pointer(Read32(self, 4)))) {
            highest = priority;
            result = candidate;
        }
    }
    return result;
}

bool CEventGroup::HasScriptCommandOfTaskType(const void* self, std::uint32_t taskType) {
    for (std::int32_t i = 0; i < Count(self); ++i) {
        if (!Event(self, i) || Type(Event(self, i)) != 0x20) continue;
        void* const task = Task(Event(self, i));
        if (task && Virtual<std::uint32_t>(task, 0x0C) == taskType) return true;
    }
    return false;
}

float CEventGroup::GetSoundLevel(void* self, const void* source, const void* position,
                                 const CEventGroupDependencies& deps) {
    float sum = 0.0f;
    for (std::int32_t i = 0; i < Count(self); ++i) {
        const void* const eventSource = Virtual<const void*>(Event(self, i), 0x34);
        if (eventSource != source && source) continue;
        const double level = deps.level00916520(Event(self, i), nullptr, source, position);
        if (level > 0.0)
            sum = static_cast<float>(deps.combine00916670(sum, static_cast<float>(level)) + sum);
    }
    return sum;
}

void CEventGroup::Destruct(void* self, const CEventGroupDependencies& deps) {
    Write32(self, 0, deps.vtable00D90084);
    Flush(self, 0);
}

void* CEventGroup::Add(void* self, void* event, std::uint8_t flag, std::uint8_t replaceWhenFull,
                       const CEventGroupDependencies& deps) {
    const auto ped = [self] { return Pointer(Read32(self, 4)); };
    if (ped()) {
        void* const object = Pointer(Read32(ped(), 0x6C));
        if (object && (Read8(object, 0x0E) || deps.taskCheck0049F3F0(object, nullptr))) return nullptr;
    }
    if (ped()) {
        bool proceed = true, handleNow = true;
        std::uint8_t first = 0, second = 0;
        if (Virtual<std::uint8_t>(event, 0x30)) {
            first = deps.query0091C370(event, nullptr, ped(), 0x4B0);
            second = deps.query0091C370(event, nullptr, ped(), 0x6A4);
            deps.query0091C370(event, nullptr, ped(), 0x12C);
            deps.call0091C230(event, nullptr, ped());
            if (!deps.query00916AC0(event, nullptr)) {
                if (Type(event) == 9 || Type(event) == 0x7D) proceed = Read8(event, 0x0C) != 0;
                else proceed = false;
            }
        }
        if ((Read8(ped(), 0x262) & 1) && !Virtual<std::uint8_t>(event, 0x4C) && Priority(event) < 0x47
            && Type(event) != 0x20 && Type(event) != 0x36 && Type(event) != 0x37) {
            proceed = false;
            handleNow = false;
        }
        if (!deps.accepts009164C0(event, nullptr, ped())) return nullptr;
        if (handleNow) {
            if (Virtual<std::uint8_t>(event, 0x30)) {
                if (first) deps.call00916AD0(event, nullptr, ped());
                if (second && !(Type(event) == 9 && (Read8(event, 0x38) & 1)))
                    deps.call0091C4B0(event, nullptr, ped());
                deps.call00916B30(event, nullptr, ped());
            }
            void* const intelligence = Pointer(Read32(ped(), 0x224));
            const std::int32_t priority = Priority(event);
            const std::uint32_t type = Type(event);
            deps.notify009C2B80(intelligence, nullptr, type, static_cast<std::uint32_t>(priority));
        }
        if (!proceed) return nullptr;
    }
    if (Count(self) >= static_cast<std::int32_t>(kCapacity)) {
        if (!replaceWhenFull || !ped()) return nullptr;
        void* const lowest = GetLowestPriorityEvent(self);
        if (!lowest) return nullptr;
        const std::int32_t lowestPriority = Priority(lowest);
        if (lowestPriority >= Priority(event)) return nullptr;
        Remove(self, lowest);
        Reorganise(self);
    } else if (Type(event) == 0x7C) {
        RemoveEventsOfType(self, 0x7C);
        Reorganise(self);
    }
    void* const clone = Virtual<void*>(event, 0x10);
    Write8(clone, 8, flag);
    if (ped()) Virtual<void>(clone, 0x2C, ped());
    SetEvent(self, Count(self), clone);
    Write32(self, 8, Read32(self, 8) + 1);
    return clone;
}

void CEventGroup::RemoveType62Matching(void* self, std::uint32_t value) {
    for (std::int32_t i = 0; i < Count(self); ++i) {
        void* const event = Event(self, i);
        if (event && Type(event) == 0x62 && Virtual<std::uint8_t>(event, 0x14, value)) {
            Delete(event);
            SetEvent(self, i, nullptr);
        }
    }
    Reorganise(self);
}

void* CEventGroup::ScalarDeletingDestructor(void* self, std::uint32_t flags,
                                            const CEventGroupDependencies& deps) {
    Destruct(self, deps);
    if (flags & 1) deps.free005B1C10(self);
    return self;
}
} }

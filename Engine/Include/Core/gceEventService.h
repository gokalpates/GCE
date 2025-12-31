#pragma once

namespace gce
{
    class EventService
    {
        public:
            EventService();
            ~EventService();

            void Initialize();
            void Shutdown();

            void PollEvents();
            void WaitEvents();

        private:
    };
}  // namespace gce
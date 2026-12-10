// include/window_event_handler.hpp
#ifndef WINDOW_EVENT_HANDLER_HPP_
#define WINDOW_EVENT_HANDLER_HPP_

#include <SFML/Graphics.hpp>
#include <optional>
#include <future>
#include "cochlea_engine.hxx"

class WindowEventHandler {
public:
    WindowEventHandler(sf::RenderWindow& window,
                       CochleaEngine& engine,
                       std::future<AudiogramReport>& audiogram_future,
                       std::optional<AudiogramReport>& latest_report,
                       bool& diagnostic_running)
        : m_window{window},
          m_engine{engine},
          m_audiogram_future{audiogram_future},
          m_latest_report{latest_report},
          m_diagnostic_running{diagnostic_running} {}

    void operator()(const sf::Event::Closed&);
    void operator()(const sf::Event::KeyPressed&);
    void operator()(const sf::Event::MouseButtonPressed&);

    // Catch-all for unhandled SFML 3.0 event types
    template <typename T>
    void operator()(const T&) {}

private:
    sf::RenderWindow& m_window;
    CochleaEngine& m_engine;
    std::future<AudiogramReport>& m_audiogram_future;
    std::optional<AudiogramReport>& m_latest_report;
    bool& m_diagnostic_running;
};

#endif

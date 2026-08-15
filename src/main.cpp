#include <SDL2/SDL.h>
#include <iostream>
#include "physics_engine.hpp"
#include <atomic>
#include "display.hpp"
#include <thread>

int main(int argc, char *args[])
{
    WindowSize window_size(1920, 1080);
    PhysicsEngine simulation(window_size);
    Display display(window_size);
    
    std::atomic<long> simulation_tickrate {};
    std::atomic<bool> is_running {true};
    simulation.initialize_game();
    std::jthread display_thread(&Display::start_display, &display, std::ref(simulation.get_circles()), std::ref(is_running), std::ref(simulation_tickrate), 144);
    simulation.loop(200'000, is_running, simulation_tickrate);
    display_thread.join();

    return 0;
}
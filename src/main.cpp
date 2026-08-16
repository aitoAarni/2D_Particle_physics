#include "parse_args.h"
#include "physics_engine.hpp"
#include "display.hpp"

int main(int argc, char *argv[])
{
    auto args = get_args(argc, argv);
    WindowSize window_size(1920, 1080);
    PhysicsEngine simulation(window_size);
    Display display(window_size);

    std::atomic<long> simulation_tickrate{0};
    std::atomic<bool> is_running{true};
    simulation.initialize_game();
    std::jthread display_thread(&Display::start_display, &display, std::ref(simulation.get_circles()), std::ref(is_running), std::ref(simulation_tickrate), 144);
    if (args.max_ticks > 0)
    {
        simulation.benchmark_loop(is_running, simulation_tickrate, args.max_ticks);
    }
    else
    {
        simulation.normal_loop(args.tick_rate, is_running, simulation_tickrate);
    }
    display_thread.join();

    return 0;
}
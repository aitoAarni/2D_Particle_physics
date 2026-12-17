#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include "display.hpp"
#include "circle.hpp"
#include <chrono>
#include <thread>
#include <atomic>
#include "collision_detection.hpp"
#include "collision_resolver.hpp"

class ParallelPhysicsEngine {
    WindowSize window_size;
    Circles circles;

public:
    ParallelPhysicsEngine(WindowSize &window_s) : window_size(window_s) {}

    void initialize_game()
    {
        float r = 15;
        circles.add_circle(Circle(800, 18, r, 0, -2, 3));
        circles.add_circle(Circle(800, 300, r, -2, -2, 8));
        circles.add_circle(Circle(700, 500, r, 1, -2, 2));
        circles.add_circle(Circle(600, 1000, r, 2, -2, 5));
        circles.add_circle(Circle(500, 1000, r, 2, -2, 5));
        circles.add_circle(Circle(400, 1000, r, 2, -2, 5));
        circles.add_circle(Circle(300, 1000, r, 2, -2, 5));
        circles.add_circle(Circle(200, 1000, r, 2, -2, 5));
        circles.add_circle(Circle(100, 800, r, 2, -2, 5));
        circles.add_circle(Circle(100, 900, r, 2, -2, 5));
        circles.add_circle(Circle(100, 700, r, 2, -2, 50));
        circles.add_circle(Circle(100, 600, r, 2, -2, 2));
        circles.add_circle(Circle(100, 500, r, 2, -2, 1));
        circles.add_circle(Circle(100, 400, r, 2, -2, 1));
        circles.add_circle(Circle(900, 410, r, 2, -2, 1));
        circles.add_circle(Circle(190, 420, r, 2, -2, 8));
        circles.add_circle(Circle(180, 30, r, 2, -2, 2));
        circles.add_circle(Circle(470, 440, r, 2, -2, 3));
        circles.add_circle(Circle(1600, 450, r, 2, -2, 5));
        circles.add_circle(Circle(1050, 460, r, 2, -2, 5));
        circles.add_circle(Circle(840, 470, r, 2, -2, 5));
        circles.add_circle(Circle(30, 480, r, 2, -2, 7));
        circles.add_circle(Circle(320, 490, r, 2, -2, 5));
        circles.add_circle(Circle(510, 400, r, 2, -2, 5));
    }

    Circles &get_circles()
    {
        return circles;
    }

    void handle_collisions()
    {
        for (int a_index = 0; a_index < circles.get_circles().size(); a_index++)
        {
            for (int b_index = a_index + 1; b_index <= circles.get_circles().size(); b_index++)
            {
                if (collision_detection(circles[a_index], circles[b_index]))
                    resolve_collision(circles[a_index], circles[b_index]);
            }
            Direction border_direction = border_collision(circles[a_index], window_size);
            if (border_direction != Direction::Undefined)
            {
                resolve_border_collision(circles[a_index], border_direction, window_size);
            }
        }
    }

    void benchmark_loop(std::atomic<bool> &is_running, std::atomic<long> &ticks_per_second, long max_ticks)
    {
        SDL_Event event;
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
        long total_ticks{0};
        while (is_running)
        {
            ticks_per_second++;
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                {
                    is_running = false;
                }
            }
            circles.move();
            handle_collisions();
            circles.update();
            if (++total_ticks >= max_ticks)
            {
                is_running = false;
            }
        }
    }
    void normal_loop(int tick_rate, std::atomic<bool> &is_running, std::atomic<long> &ticks_per_second)
    {
        SDL_Event event;
        std::this_thread::sleep_for(std::chrono::milliseconds(250));
        auto frame_delta = std::chrono::microseconds(1'000'000 / tick_rate);
        while (is_running)
        {
            ticks_per_second++;
            auto frame_start = std::chrono::steady_clock::now();
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                {
                    is_running = false;
                }
            }
            circles.move();
            handle_collisions();
            circles.update();
            std::this_thread::sleep_until(frame_start + frame_delta);
        }
    }
}
#pragma once
#include <vector>
#include <SDL2/SDL.h>
#include <cmath>
#include <iostream>
#include <format>
#include "structs.hpp"
#include "object.hpp"
#include <atomic>


class Circle : public Object
{
    Vector position;
    float radius;
    float mass;
    float inverse_mass;

public:
    Circle(float x_initial, float y_initial, float r, float x_vel = 5, float y_vel = 5, float m = 2)
        : Object(x_vel, y_vel), position(x_initial, y_initial), radius(r), mass(m), inverse_mass(1 / m) {}

    void move()
    {

        position.x += velocity.x;
        position.y += velocity.y;
    }
    void move(float delta_x, float delta_y)
    {
        position.x += delta_x;
        position.y += delta_y;
    }
    const Vector &get_position() const
    {
        return position;
    }
    float get_x() const
    {
        return position.x;
    }
    float get_y() const
    {
        return position.y;
    }
    float get_radius() const
    {
        return radius;
    }
    float get_mass() const
    {
        return mass;
    }
    float get_inverse_mass() const
    {
        return inverse_mass;
    }

    void set_y(float new_y)
    {
        position.y = new_y;
    }
    void set_x(float new_x)
    {
        position.x = new_x;
    }
    void set_radius(float r)
    {
        if (r < 0)
        {
            throw std::runtime_error("Radius can't be set to non-positive numbers");
        }
        radius = radius;
    }
    void set_mass(float m)
    {
        if (m <= 0)
        {
            throw std::runtime_error("Mass can't be set to non-positive numbers");
        }
        mass = m;
        inverse_mass = 1 / m;
    }
};

class Circles
{
    std::vector<Circle> write_buffer_circles;
    std::vector<Circle> read_buffer_circles;
    std::atomic_flag lock;

public:
    Circles() = default;
    Circles(std::initializer_list<Circle> l) : write_buffer_circles(l), read_buffer_circles(l), lock(false) {}

    void add_circle(Circle obj)
    {
        write_buffer_circles.push_back(obj);
        read_buffer_circles.push_back(obj);
    }


    const std::vector<Circle> &get_circles()
    {
        return write_buffer_circles;
    }


    Circle &operator[](int index)
    {
        return write_buffer_circles[index];
    }

    void move()
    {
        for (int i = 0; i < read_buffer_circles.size(); i++)
        {
            write_buffer_circles[i].set_x(read_buffer_circles[i].get_x());
            write_buffer_circles[i].set_y(read_buffer_circles[i].get_y());
            write_buffer_circles[i].set_velocity(read_buffer_circles[i].get_velocity());
            write_buffer_circles[i].move();
        }
    }

    void acquire_lock() {
        while (lock.test());
        while (lock.test_and_set());
    }

    void release_lock() {
        lock.clear();
    }

    void update() {
        acquire_lock();        
        std::swap(read_buffer_circles, write_buffer_circles);
        release_lock();
    }
};
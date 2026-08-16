#pragma once
#include <string_view>
#include "structs.hpp"
#include "tools.hpp"

Args get_args(int argc, char *argv[])
{
    Args args;
    for (int i = 0; i < argc; i++)
    {
        std::string_view arg(argv[i]);
        if (arg == "--ticks" || arg == "-t")
        {
            long ticks{1'000'000};
            if (1+i < argc && is_digit(static_cast<std::string_view>(argv[1+i])))
            {
                ticks = std::stoi(argv[++i]) * 1'000'000;
            }
            args.max_ticks = ticks;
        } else if (arg == "--tick-rate" || arg == "-tr") {
            long tick_rate {144};
            if (1+i < argc && is_digit(static_cast<std::string_view>(argv[1+i])))
            {
                tick_rate = std::stoi(argv[++i]);
            }
            args.tick_rate = tick_rate;
        }
    }
    return args;
}
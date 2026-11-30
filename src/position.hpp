#pragma once /* keeps the file from being read twice by the compiler */

struct Position {
    int x {0};
    int y {0};
};

// compares two positions for equality
bool operator==(Position const& a, Position const& b);


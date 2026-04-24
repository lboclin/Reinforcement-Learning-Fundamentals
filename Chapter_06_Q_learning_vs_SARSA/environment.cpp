#include "environment.h"

Environment::Environment(double cliff_reward) {
    double cf = cliff_reward;
    grid = {{-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
            {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
            {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
            {-1, cf, cf, cf, cf, cf, cf, cf, cf, cf, cf, -1}
    };
    loc = {3, 0};
    terminated = false;
}

std::pair<int, int> Environment::get_loc() {
    return loc;
}

void Environment::reset() {
    loc = {3,0};
    terminated = false;
}

double Environment::step(int action) {
    if (action == 0 && loc.second != 0) {
        loc.second--;
    } else if (action == 1 && loc.first != 0) {
        loc.first--;
    } else if (action == 2 && loc.second != 11) {
        loc.second++;
    } else if (action == 3 && loc.first != 3) {
        loc.first++;
    }

    if (loc.first == 3 && loc.second == 11) terminated = true;

    if (loc.first == 3 && loc.second != 0 && loc.second != 11) terminated = true;

    return grid[loc.first][loc.second];
}
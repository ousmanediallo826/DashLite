#include <iostream>
#include <array>
#include <string>
#include <cassert>
#include <string_view>
#include <vector>
#include <cmath>
#include <iomanip>


constexpr double basePayDollars{3.0};
constexpr double perKmDollars{1.5};
constexpr int maxDashers{10};


int main()
{
    std::cout << std::fixed << std::setprecision(2) << basePayDollars << perKmDollars << maxDashers;

    return 0;
}
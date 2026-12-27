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

// Step 1: Location, distance, enums (20 min)



struct Location
{
    double xkm{};
    double ykm{};
};

double distanceKm(const Location& a, const Location& b)
{
    double x_value = b.xkm - a.xkm;
    double y_value = b.ykm - a.ykm;
    double distance = std::sqrt((x_value * x_value) + (y_value * y_value));
    return distance;


}

enum class DasherStatus{offline, available, onDelivery};

enum class OrderStatus{waiting, offered, assigned, pickedUp, delivered};

const std::string_view toString(const DasherStatus& dasher)
{
    switch (dasher)
    {
        case DasherStatus::available:  return "AVAILABLE";
        case DasherStatus::offline:     return "OFFLINE";
        case DasherStatus::onDelivery: return "ON DELIVERY";
    }
    return "???";
}

const std::string_view toString(const OrderStatus& order)
{
    switch (order)
    {
        case OrderStatus::assigned:   return "ASSIGNED";
        case OrderStatus::delivered:  return "DELIVERED";
        case OrderStatus::offered:    return "OFFERED";
        case OrderStatus::pickedUp:   return "PICKED UP";
        case OrderStatus::waiting:    return "WAITING";
    }
    return "???";
}


// Step 2: Customer (20 min)

class Customer
{
    public:
        Customer(int customerId, const std::string& n, Location h)
        : id{ customerId }, name{ n }, home{ h }
        {
            assert(!name.empty() && "Name should not be empty");
        }
        Customer(int customerId, const std::string& n)
        :  id(customerId), name(n), home{0.0, 0.0} {};

        int getId() const 
        {
            return id;
        }
        const std::string& getName() const 
        {
            return name;
        }
        const Location& getHome() const 
        {
            return home;
        }


    private:
        int id;
        std::string name;
        Location home;
};











int main()
{
    std::cout << std::fixed << std::setprecision(2) << basePayDollars << perKmDollars << maxDashers << '\n';;

    std::cout << distanceKm(Location{ 0.0, 0.0 }, Location{ 3.0, 4.0 }) <<'\n';
    std::cout << toString(DasherStatus::onDelivery) << '\n';

     Customer s1{ 0, "Maya", Location{ 4.0, 4.0 } };
     std::cout << s1.getId() << ": " << s1.getName() << ": " ;
     std::cout << s1.getHome().xkm << ", " << s1.getHome().ykm << '\n';

     Customer s2{ 1, "Leo" } ;

     std::cout << s2.getId() << ": " << s2.getName() << ": " ;         
     std::cout << s2.getHome().xkm << ", " << s2.getHome().ykm << '\n';

    return 0;
}
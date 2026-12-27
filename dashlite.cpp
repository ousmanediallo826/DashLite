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


// Step 3: Order, the status machine (45 min)


class Orders
{
    public:
        Orders(int orderId, const std::string& name, const std::string& rest,
        Location from, Location to, double baseDollars)
        : id{ orderId }, customerName{ name }, restaurant{ rest }, pickup{ from } , dropoff{ to },
        payDollars{ baseDollars + (perKmDollars * distanceKm(from, to)) }

        {
            

            assert(!customerName.empty() && "Customer Name should be provided.");
            assert(!restaurant.empty() && "Restaurant name should be provided.");
        }

        bool offerTo(int dasherId)
        {
           if (status != OrderStatus::waiting ||
                dasherId < 0 ||
                static_cast<size_t>(dasherId) >= declinedBy.size() ||
                declinedBy[static_cast<std::size_t>(dasherId)]) {
            return false;
        }

        status = OrderStatus::offered;
        offered = dasherId;
        return true;


        }



        bool decline()
        {
            if(status != OrderStatus::offered) {return false;}

            declinedBy[static_cast<std::size_t>(offered)] = true;
            status = OrderStatus::waiting;
            offered = -1;
            return true;
        }

        bool accept()
        {
            if( status != OrderStatus::offered) { return false;}
            assignedDasher = offered;
            status = OrderStatus::assigned;
            return true;

        }

        bool pickUp()
        {
            if(status != OrderStatus::assigned) { return false; }
            status = OrderStatus::pickedUp;
            return true;
        }

        bool deliver()
        {
            if(status != OrderStatus::pickedUp) { return false; }
            status = OrderStatus::delivered;
            return true;
        }


        bool wasDeclinedBy(int dasherId) const 
        {
           if (dasherId < 0 || static_cast<std::size_t>(dasherId) >= declinedBy.size()) {
                return false;
            }
            return declinedBy[static_cast<std::size_t>(dasherId)];
        }

        int getId() const 
        {
            return id;
        }

        int getOffered() const 
        {
            return offered;
        }
        int getAssignedDasher() const 
        {
            return assignedDasher;
        }
        double getPayDollars() const 
        {
            return payDollars;
        }
        Location getPickedUpLocation() const 
        {
            return pickup;
        }
        Location getDropOffLocation() const 
        {
            return dropoff;
        }
        OrderStatus getStatus() const {
        return status;
       }

    private:
        int id;
        std::string customerName;
        std::string restaurant;
        Location pickup;
        Location dropoff;
        double payDollars;
        OrderStatus status{ OrderStatus::waiting};
        int assignedDasher{ -1 };
        int offered{ -1 };
        std::array<bool, maxDashers> declinedBy{};
};










int main()
{

    // 1. Construct an Orders object (adjust arguments to match your constructor)
    Location pickup{0.0, 0.0};
    Location dropoff{3.0, 4.0}; // distanceKm = 5.0
   Orders order(101, "Alice", "Joe's Pizza", pickup, dropoff, basePayDollars); // payDollars = 3.00 + 1.50 * 5.0 = 10.50

    // 2. Verify initial state & getters
    assert(order.getId() == 101);
    assert(order.getStatus() == OrderStatus::waiting);
    assert(order.getOffered() == -1);
    assert(order.getAssignedDasher() == -1);
    assert(order.getPayDollars() == 10.50);

    // 3. Test invalid transitions from 'waiting' (must return false)
    assert(!order.accept());
    assert(!order.decline());
    assert(!order.pickUp());
    assert(!order.deliver());

    // 4. Offer to Dasher 0, then decline
    assert(order.offerTo(0));
    assert(order.getStatus() == OrderStatus::offered);
    assert(order.getOffered() == 0);

    // Cannot offer again while already offered
    assert(!order.offerTo(1));

    assert(order.decline());
    assert(order.getStatus() == OrderStatus::waiting);
    assert(order.getOffered() == -1);
    assert(order.wasDeclinedBy(0));
    assert(!order.wasDeclinedBy(1));

    // 5. Verify Dasher 0 cannot be offered the same order again
    assert(!order.offerTo(0));
    assert(order.getStatus() == OrderStatus::waiting);

    // 6. Offer to Dasher 1 and complete full delivery lifecycle
    assert(order.offerTo(1));
    assert(order.accept());
    assert(order.getStatus() == OrderStatus::assigned);
    assert(order.getAssignedDasher() == 1);

    // Cannot deliver before picking up
    assert(!order.deliver());

    assert(order.pickUp());
    assert(order.getStatus() == OrderStatus::pickedUp);

    assert(order.deliver());
    assert(order.getStatus() == OrderStatus::delivered);

    // 7. Verify no further actions work after 'delivered'
    assert(!order.offerTo(2));
    assert(!order.decline());
    assert(!order.accept());
    assert(!order.pickUp());
    assert(!order.deliver());

    std::cout << "All Orders tests passed!\n";
    return 0;

}
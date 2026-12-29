#include <iostream>
#include <array>
#include <string>
#include <cassert>
#include <string_view>
#include <vector>
#include <cmath>
#include <iomanip>


// constexpr double basePayDollars{3.0};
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




// Step 4: Dasher (40 min)

class Dasher
{
    public:
    Dasher(int dasherId, std::string& n, double minPay = 5.0)
    : id{ dasherId}, name{ n }, minPayDollars{ minPay }
    {
        assert(!name.empty() && "Name should not be empty.");

        if(minPay < 5.0) { minPay = 5.0;}
        
    }

    bool goOnline(Location& loc)
    {
        if(status != DasherStatus::offline) { return false;}
        location = {loc.xkm, loc.ykm};
        status = DasherStatus::available;
        return true;

    }

    bool goOffline() 
    {
        if(status == DasherStatus::onDelivery) { return false;}
        status = DasherStatus::offline;
        return true;
    }

    bool startDelivery(int oderId, Location pickup)
    {
        if(status != DasherStatus::available) { return false;}
        currentOrderId =oderId;
        status = DasherStatus::onDelivery;
        location = pickup;
        return true;

    }
    bool finishDelivery(double pay, Location dropoff)
    {
        if(status != DasherStatus::onDelivery) { return false;}
        earningDollars += pay;
        deliveries = deliveries + 1;
        location = dropoff;
        currentOrderId = -1;
        status = DasherStatus::available;
        return true;
    }
    bool wouldAccept(const Orders& o) const
    {
        return o.getPayDollars() >= minPayDollars;
    }
    int getId() const 
    {
        return id;
    }

    const std::string& getName() const 
    {
        return name;
    }
    Location getLocation() const 
    {
        return location;
    }
    DasherStatus getStatus() const 
    {
        return status;
    }
    double getMinimumPay() const 
    {
        return minPayDollars;
    }
    int getDeliveries() const 
    {
        return deliveries;
    }
    double getEarnings() const 
    {
        return earningDollars;
    }


    private:
        int id;
        std::string name;
        double minPayDollars;
        Location location{};
        DasherStatus status{ DasherStatus::offline };
        int deliveries{ 0 };
        double earningDollars{ 0.0 };
        int currentOrderId{ -1 };
};







bool isSameMoney(double a, double b) {
return std::fabs(a - b) < 1e-6;       
   }                                 
 int main()
     {
        Location startLoc{1.0, 2.0};
    Location pickupLoc{3.0, 4.0};
    Location dropoffLoc{5.0, 6.0};

    std::string dasherName = "Alex";
    Dasher d(101, dasherName, 8.00);

    // Verify initial state & getters
    assert(d.getId() == 101);
    assert(d.getName() == "Alex");
    assert(isSameMoney(d.getMinimumPay(), 8.00));
    assert(d.getDeliveries() == 0);
    assert(isSameMoney(d.getEarnings(), 0.00));
    assert(d.getStatus() == DasherStatus::offline);

    // 2. Test order acceptance ($8.00 min: decline $4.50, accept $10.50 & $8.00)
    // Identical pickup & dropoff (distance = 0) makes payDollars == baseDollars
    Orders lowOrder(1, "Sam", "Joe's Pizza", pickupLoc, pickupLoc, 4.50);
    Orders goodOrder(2, "Jordan", "Taco Spot", pickupLoc, pickupLoc, 10.50);
    Orders exactMinOrder(3, "Taylor", "Burger Barn", pickupLoc, pickupLoc, 8.00);

    assert(!d.wouldAccept(lowOrder));
    assert(d.wouldAccept(goodOrder));
    assert(d.wouldAccept(exactMinOrder));

    // 3. Test invalid transitions while offline
    assert(!d.startDelivery(goodOrder.getId(), pickupLoc));
    assert(!d.finishDelivery(10.50, dropoffLoc));

    // 4. Go Online
    assert(d.goOnline(startLoc));
    assert(d.getStatus() == DasherStatus::available);
    assert(!d.goOnline(dropoffLoc));

    // 5. Start Delivery & verify goOffline() returns false mid-delivery
    assert(d.startDelivery(goodOrder.getId(), pickupLoc));
    assert(d.getStatus() == DasherStatus::onDelivery);
    assert(!d.goOffline());
    assert(d.getStatus() == DasherStatus::onDelivery);

    // 6. Finish Delivery & verify updated earnings, deliveries, and status
    assert(d.finishDelivery(10.50, dropoffLoc));
    assert(d.getStatus() == DasherStatus::available);
    assert(d.getDeliveries() == 1);
    assert(isSameMoney(d.getEarnings(), 10.50));

    // 7. Go Offline now that delivery is complete
    assert(d.goOffline());
    assert(d.getStatus() == DasherStatus::offline);

    std::cout << "All Dasher tests passed!\n";

    return 0;

}
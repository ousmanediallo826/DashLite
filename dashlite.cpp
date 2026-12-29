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




// Step 4: Dasher (40 min)

class Dasher
{
    public:
    Dasher(int dasherId, const std::string& n, double minPay = 5.0)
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



//  Step 5: Platform storage (30 min)

class Platform
{
    public:
        Platform() = default;
        Platform(const Platform&) = delete;
        Platform& operator=(const Platform&) = delete;


        int addCustomer(const std::string& name, Location home)
        {
            int newId = static_cast<int>(customers.size());
            customers.push_back(Customer{newId, name, home});
            return newId;
        }
        int addDasher(const std::string& name, double minPay = 5.0)
        {
            assert(dashers.size() < maxDashers);
            int newId = static_cast<int>(dashers.size());
            dashers.push_back(Dasher{newId, name, minPay});
            return newId;
        }

        int submitOrder(int customerId, const std::string& restaurant, Location pickup)

        {
            assert(customerId >= 0 && static_cast<std::size_t>(customerId) < customers.size());
            const Customer& cust = customers[static_cast<std::size_t>(customerId)];
            const std::string& custName = cust.getName();
            Location dropoff = cust.getHome();
            int newId = static_cast<int>(orders.size());
            orders.push_back(Orders{newId, custName, restaurant, pickup, dropoff, basePayDollars});

            std::cout << "order #" << newId
            << " submitted by " << cust.getName()
            << " ($" << std::fixed << std::setprecision(2)
            << orders.back().getPayDollars() << ")\n";

            return newId;

        }

        void dasherOnline(int dasherId, Location where)
        {
            Dasher& d = dasherAt(dasherId);
            bool ok = d.goOnline(where);
            if (ok) {
                std::cout << "Dasher #" << dasherId << " (" << d.getName() << ") is now online.\n";
            } else {
                std::cout << "Dasher #" << dasherId << " (" << d.getName() << ") could not go online.\n";
            }
        }

        void dasherOffline(int dasherId)
            {
                Dasher& d = dasherAt(dasherId);
                bool ok = d.goOffline();
                if (ok) {
                    std::cout << "Dasher #" << dasherId << " (" << d.getName()
                     << ") is now offline.\n";
                } else {
                    std::cout << "Dasher #" << dasherId << " (" << d.getName()
                     << ") could not go offline (currently on delivery).\n";
                }
            }



    private:
        std::vector<Customer> customers{};
        std::vector<Dasher> dashers{};
        std::vector<Orders> orders{};
        Dasher& dasherAt(int id)
        {
            assert(id >= 0 && static_cast<std::size_t>(id)  < dashers.size());
            return dashers[static_cast<std::size_t>(id)];
        }

};





bool isSameMoney(double a, double b) {
return std::fabs(a - b) < 1e-6;       
   }                                 

   int main() {
    Platform app;

    // 1. Verify adding 3 dashers returns IDs 0, 1, and 2
    int d0 = app.addDasher("Alex", 8.00);
    int d1 = app.addDasher("Sam");        // Uses default minPay = 5.0
    int d2 = app.addDasher("Jordan", 6.50);

    assert(d0 == 0);
    assert(d1 == 1);
    assert(d2 == 2);

    // 2. Add customer Maya and submit an order
    // (Adjust pickup/home distance if needed so payDollars equals $10.50)
    Location mayaHome{3.0, 4.0};
    Location restaurantLoc{0.0, 0.0}; // 5.0 km away if distanceKm is Euclidean

    int mayaId = app.addCustomer("Maya", mayaHome);
    assert(mayaId == 0);

    int orderId = app.submitOrder(mayaId, "Joe's Pizza", restaurantLoc);
    assert(orderId == 0);
    // Expected console output: order #0 submitted by Maya ($10.50)

    // 3. Test dasherOnline and dasherOffline controls
    app.dasherOnline(d0, restaurantLoc);  // Should succeed
    app.dasherOnline(d0, restaurantLoc);  // Should refuse (already online)
    app.dasherOffline(d0);                // Should succeed

    // 4. Verify copy constructor is deleted (uncomment to test compiler error, then re-comment)
    // Platform copy{ app };

    std::cout << "All Step 5 Platform tests passed!\n";
    return 0;
}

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
       const std::string& getCustomerName() const
{
    return customerName;
}

const std::string& getRestaurant() const
{
    return restaurant;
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


            void dispatch()
{
    for (Orders& o : orders)
    {
        while (o.getStatus() == OrderStatus::waiting)
        {
            int dasherId = nearestFreeDasher(o);
            if (dasherId == -1) {
                std::cout << "order #" << o.getId() << " still waiting (no available dasher)\n";
                break;
            }

            Dasher& d = dasherAt(dasherId);
            double dist = distanceKm(d.getLocation(), o.getPickedUpLocation());

            o.offerTo(dasherId);
            std::cout << "order #" << o.getId()
                      << " offered to " << d.getName()
                      << " (" << std::fixed << std::setprecision(2) << dist << " km): ";

            if (d.wouldAccept(o)) {
                o.accept();
                d.startDelivery(o.getId(), o.getPickedUpLocation());
                std::cout << "accepted\n";
            } else {
                o.decline();
                std::cout << "declined\n";
            }
        }
    }
}

    void pickUp(int orderId)
{
    assert(orderId >= 0 && static_cast<std::size_t>(orderId) < orders.size());
    Orders& o = orders[static_cast<std::size_t>(orderId)];

    if (o.pickUp()) {
        std::cout << "order #" << orderId << " picked up\n";
    } else {
        std::cout << "order #" << orderId << " cannot be picked up (status: "
                  << toString(o.getStatus()) << ")\n";
    }
}

void deliver(int orderId)
{
    assert(orderId >= 0 && static_cast<std::size_t>(orderId) < orders.size());
    Orders& o = orders[static_cast<std::size_t>(orderId)];

    if (!o.deliver()) {
        std::cout << "order #" << orderId << " cannot be delivered (status: "
                  << toString(o.getStatus()) << ")\n";
        return;
    }

    int dasherId = o.getAssignedDasher();
    Dasher& d = dasherAt(dasherId);
    d.finishDelivery(o.getPayDollars(), o.getDropOffLocation());

    std::cout << "order #" << orderId << " delivered by " << d.getName() << "\n";
}

void report() const
{
    double totalDeliveredPaid = 0.0;

    std::cout << "=== Orders ===\n";
    for (const Orders& o : orders)
    {
        std::string dasherLabel = (o.getAssignedDasher() == -1)
            ? "none"
            : dashers[static_cast<std::size_t>(o.getAssignedDasher())].getName();

        std::cout << "order #" << o.getId()
                  << " | " << o.getRestaurant()
                  << " | customer: " << o.getCustomerName()
                  << " | $" << std::fixed << std::setprecision(2) << o.getPayDollars()
                  << " | status: " << toString(o.getStatus())
                  << " | dasher: " << dasherLabel << "\n";

        if (o.getStatus() == OrderStatus::delivered) {
            totalDeliveredPaid += o.getPayDollars();
        }
    }

    std::cout << "=== Dashers ===\n";
    for (const Dasher& d : dashers)
    {
        std::cout << d.getName()
                  << " | status: " << toString(d.getStatus())
                  << " | deliveries: " << d.getDeliveries()
                  << " | earnings: $" << std::fixed << std::setprecision(2)
                  << d.getEarnings() << "\n";
    }

    std::cout << "Total paid for delivered orders: $"
              << std::fixed << std::setprecision(2) << totalDeliveredPaid << "\n";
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

        int nearestFreeDasher(const Orders& o) const
        {
            int bestId = -1;
            double bestDist = std::numeric_limits<double>::max();

            for (const Dasher& d : dashers)
    {
        if (d.getStatus() != DasherStatus::available) {
            continue;
        }
        if (o.wasDeclinedBy(d.getId())) {
            continue;
        }

        double dist = distanceKm(d.getLocation(), o.getPickedUpLocation());
        if (dist < bestDist) {
            bestDist = dist;
            bestId = d.getId();
        }
    }

    return bestId;
}

};





bool isSameMoney(double a, double b) {
return std::fabs(a - b) < 1e-6;       
   } ;                                



   int main() {
    Platform app;

    // 1. Register customers
    int maya = app.addCustomer("Maya", Location{0.0, 4.0});
    int leo  = app.addCustomer("Leo",  Location{5.0, 5.0});

    // 2. Register dashers (Alex requires $15.00 min; Sam accepts $6.00 min)
    int alex = app.addDasher("Alex", 15.00);
    int sam  = app.addDasher("Sam",   6.00);

    // 3. Bring dashers online at their starting locations
    Location pizzaShop{0.0, 0.0};
    Location tacoSpot{3.0, 4.0};

    app.dasherOnline(alex, Location{1.0, 0.0}); // 1.0 km from pizzaShop
    app.dasherOnline(sam,  Location{2.0, 0.0}); // 2.0 km from pizzaShop

    // 4. Submit two orders
    int order0 = app.submitOrder(maya, "Joe's Pizza", pizzaShop);
    int order1 = app.submitOrder(leo,  "Taco Spot",   tacoSpot);

    // 5. First dispatch:
    // - Order #0 offered to Alex (closest) -> declined (< $15.00), rolls over to Sam -> accepted!
    // - Order #1 offered to Alex (only free dasher) -> declined (< $15.00), remains waiting
    std::cout << "\n--- First Dispatch ---\n";
    app.dispatch();

    // 6. Attempt invalid actions mid-delivery
    std::cout << "\n--- Guardrail Checks ---\n";
    app.dasherOffline(sam); // Refused: Sam is currently onDelivery
    app.deliver(order0);    // Refused: Order #0 is assigned, not pickedUp yet

    // 7. Complete Order #0 (pickUp -> deliver frees Sam and moves Sam to Maya's home)
    std::cout << "\n--- Pick Up & Deliver Order #0 ---\n";
    app.pickUp(order0);
    app.deliver(order0);

    // 8. Second dispatch: Sam is now available again and picks up waiting Order #1
    std::cout << "\n--- Second Dispatch ---\n";
    app.dispatch();
    app.pickUp(order1);
    app.deliver(order1);

    // 9. Print final summary report
    std::cout << "\n--- Final Report ---\n";
    app.report();

    return 0;
}

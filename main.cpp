#include <iostream>
#include <map>
#include <deque>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;
struct Order {
    string id;
    string side;
    double price;
    int quantity;
};
class OrderBook {
    map<double, deque<Order>, greater<double>> bids;
    map<double, deque<Order>> asks;
public:
    void processOrder(Order order) {
        if (order.side == "BUY") {
            matchBuy(order);
            if (order.quantity > 0 && order.price != 0) {
                bids[order.price].push_back(order);
            }
        } else if (order.side == "SELL") {
            matchSell(order);
            if (order.quantity > 0 && order.price != 0) {
                asks[order.price].push_back(order);
            }
        }
    }
    void matchBuy(Order &buy) {
        while (buy.quantity > 0 && !asks.empty()) {
            auto it = asks.begin();
            if (buy.price != 0 && buy.price < it->first) {
                break;
            }
            deque<Order> &sellOrders = it->second;
            Order &sell = sellOrders.front();
            if (buy.id == sell.id) {
                break;
            }
            int tradeQty = min(buy.quantity, sell.quantity);
            double tradePrice = sell.price;

            cout << "TRADE " << buy.id << " " << sell.id << " "
                 << fixed << setprecision(2) << tradePrice << " "
                 << tradeQty << endl;
            buy.quantity -= tradeQty;
            sell.quantity -= tradeQty;

            if (sell.quantity == 0) {
                sellOrders.pop_front();
            }
            if (sellOrders.empty()) {
                asks.erase(it);
            }
        }
    }
    void matchSell(Order &sell) {
        while (sell.quantity > 0 && !bids.empty()) {
            auto it = bids.begin();
            if (sell.price != 0 && sell.price > it->first) {
                break;
            }
            deque<Order> &buyOrders = it->second;
            Order &buy = buyOrders.front();
            if (sell.id == buy.id) {
                break;
            }
            int tradeQty = min(sell.quantity, buy.quantity);
            double tradePrice = buy.price;
            cout << "TRADE " << buy.id << " " << sell.id << " "
                 << fixed << setprecision(2) << tradePrice << " "
                 << tradeQty << endl;
            sell.quantity -= tradeQty;
            buy.quantity -= tradeQty;
            if (buy.quantity == 0) {
                buyOrders.pop_front();
            }
            if (buyOrders.empty()) {
                bids.erase(it);
            }
        }
    }
    void cancelOrder(string orderId) {
        for (auto it = bids.begin(); it != bids.end(); it++) {
            deque<Order> &orders = it->second;
            for (auto q = orders.begin(); q != orders.end(); q++) {
                if (q->id == orderId) {
                    orders.erase(q);
                    cout << "CANCELLED " << orderId << endl;
                    if (orders.empty()) {
                        bids.erase(it);
                    }
                    return;
                }
            }
        }
        for (auto it = asks.begin(); it != asks.end(); it++) {
            deque<Order> &orders = it->second;
            for (auto q = orders.begin(); q != orders.end(); q++) {
                if (q->id == orderId) {
                    orders.erase(q);
                    cout << "CANCELLED " << orderId << endl;
                    if (orders.empty()) {
                        asks.erase(it);
                    }
                    return;
                }
            }
        }
        cout << "ORDER NOT FOUND " << orderId << endl;
    }
    void printBook() {
        cout << "-- Book --" << endl;
        cout << "ASK:" << endl;
        int count = 0;
        for (auto it = asks.begin(); it != asks.end() && count < 5; it++, count++) {
            int totalQty = 0;
            for (Order o : it->second) {
                totalQty += o.quantity;
            }
            cout << fixed << setprecision(2) << it->first << " x " << totalQty << endl;
        }
        if (asks.empty()) {
            cout << "(empty)" << endl;
        }
        cout << "BID:" << endl;
        count = 0;
        for (auto it = bids.begin(); it != bids.end() && count < 5; it++, count++) {
            int totalQty = 0;
            for (Order o : it->second) {
                totalQty += o.quantity;
            }
            cout << fixed << setprecision(2) << it->first << " x " << totalQty << endl;
        }
        if (bids.empty()) {
            cout << "(empty)" << endl;
        }
    }
};
int main() {
    OrderBook book;
    string line;
    cout << "Enter orders. Example: O1 BUY 100.50 10" << endl;
    cout << "For cancel: CANCEL O1" << endl;
    cout << "Press Ctrl+Z then Enter to finish input on Windows." << endl;
    while (getline(cin, line)) {
        if (line.empty()) {
            continue;
        }
        stringstream ss(line);
        string first;
        ss >> first;
        if (first == "CANCEL") {
            string orderId;
            ss >> orderId;
            book.cancelOrder(orderId);
        } else {
            Order order;
            order.id = first;
            ss >> order.side >> order.price >> order.quantity;
            if (order.quantity <= 0) {
                cout << "INVALID ORDER " << order.id << endl;
            } else {
                book.processOrder(order);
            }
        }
    }
    book.printBook();
    return 0;
}
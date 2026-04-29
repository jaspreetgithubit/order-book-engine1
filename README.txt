This project is a basic implementation of an order book in C++. It takes BUY and SELL orders and matches them based on price and time priority. It supports both limit orders (price > 0) and market orders (price = 0). It also supports cancelling an order and shows the final order book after all inputs.

The input is given in format like “O1 BUY 100.50 10” and for cancelling “CANCEL O1”. The output shows trades in format “TRADE BUY_ORDER SELL_ORDER PRICE QUANTITY”.

For implementation, I used map to keep prices sorted and deque to maintain order sequence at same price. Separate structures are used for BUY and SELL sides.

To run the code, compile using g++ main.cpp -o app and then run using app.exe. After entering input, press Ctrl + Z and Enter to finish.

This is a simple in-memory system, so data is not saved. Cancel operation is not fully optimized. The project shows basic working of an order matching system


ek vari chla ke t
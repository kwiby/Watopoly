export module watopoly:bank;

import payee;
import :property;

using namespace std;

export class Bank : public Payee {
    public:
        void receive(int amount) override; // Does nothing (bank has unlimited money)!
        void auction(Property& property);
};

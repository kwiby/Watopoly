export module payee;

using namespace std;

export class Payee {
    public:
        // Destructor
        virtual ~Payee() = default;

        // Payment Handling
        virtual void receive(int amount) = 0;
};

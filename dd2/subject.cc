export module subject;

import observer;

using namespace std;

// Subject half of the Observer Pattern (see Plan of Attack 3.1).
// Board is the concrete subject.
export class Subject {
    public:
        // Destructor
        virtual ~Subject() = default;

        // Observer Methods
        virtual void attach(Observer* observer) = 0; // Does NOT take ownership of the observer.
        virtual void notifyObservers() = 0;
};

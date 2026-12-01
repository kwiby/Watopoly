export module observer;

using namespace std;

// Observer half of the Observer Pattern (see Plan of Attack 3.1).
// TextDisplay is the concrete observer of the Board.
export class Observer {
    public:
        // Destructor
        virtual ~Observer() = default;

        // Called BY the subject (in Subject::notifyObservers()) whenever its visual state changes.
        // The observer reacts here, e.g. TextDisplay redraws the board.
        virtual void update() = 0;
};

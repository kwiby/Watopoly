module tims_cup_pool;

using namespace std;

// Basic Constructor
TimsCupPool::TimsCupPool(): count{0} {}

// Cup Methods
bool TimsCupPool::tryAward() {
    if (!isAvailable()) return false;

    count++;
    return true;
}

void TimsCupPool::destroy(int numCups) {
    count -= numCups;
    if (count < 0) count = 0;
}

// Getters & Setters
int TimsCupPool::getCount() const {
    return count;
}

bool TimsCupPool::isAvailable() const {
    return count < MAX_CUPS;
}

void TimsCupPool::setCount(int count) {
    if (count < 0) count = 0;
    if (count > MAX_CUPS) count = MAX_CUPS;

    this->count = count;
}

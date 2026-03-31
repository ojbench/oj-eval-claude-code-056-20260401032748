#include <iostream>
#include <set>
#include <algorithm>
using namespace std;

struct Interval {
    int l, r;

    bool operator<(const Interval& other) const {
        if (l != other.l) return l < other.l;
        return r < other.r;
    }

    // Check if two intervals overlap
    bool overlaps(const Interval& other) const {
        return !(r < other.l || other.r < l);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    set<Interval> intervals;

    for (int i = 0; i < n; i++) {
        char op;
        cin >> op;

        if (op == 'A') {
            int l, r;
            cin >> l >> r;

            Interval newInterval = {l, r};

            // Find and remove all overlapping intervals
            int count = 0;
            auto it = intervals.begin();
            while (it != intervals.end()) {
                if (it->overlaps(newInterval)) {
                    it = intervals.erase(it);
                    count++;
                } else {
                    ++it;
                }
            }

            // Add the new interval
            intervals.insert(newInterval);

            cout << count << "\n";
        } else { // op == 'B'
            cout << intervals.size() << "\n";
        }
    }

    return 0;
}

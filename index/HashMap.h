
#pragma once

// Hash table with LINEAR PROBING.
// Initial capacity 11.
// Uses EMPTY, OCCUPIED and DELETED states.
// Values are stored as given (Incident*); the table never deletes them.

template <typename K, typename V>
class HashMap {

    enum State {
        EMPTY,
        OCCUPIED,
        DELETED
    };

    struct Entry {
        K key;
        V val;
        State state;

        Entry() {
            state = EMPTY;
        }
    };

    Entry* table;
    int cap;
    int count;
    int deletedCount;

    static bool isPrime(int n) {
        if (n < 2) return false;

        for (long i = 2; i * i <= n; ++i)
            if (n % i == 0)
                return false;

        return true;
    }

    static int nextPrime(int n) {
        while (!isPrime(n))
            ++n;

        return n;
    }

    static int hf(const K& k, int c) {
        return (int)(k % c);
    }

    double loadFactor() const {
        return (double)(count + deletedCount) / cap;
    }

    bool insertKV(const K& k, const V& v) {

        int hi = hf(k, cap);
        int firstFree = -1;

        for (int probs = 0; probs < cap; probs++) {

            if (table[hi].state == OCCUPIED) {

                if (table[hi].key == k)
                    return false;
            }

            else if (table[hi].state == DELETED) {

                if (firstFree == -1)
                    firstFree = hi;
            }

            else {

                if (firstFree == -1)
                    firstFree = hi;

                break;
            }

            hi = (hi + 1) % cap;
        }

        if (firstFree == -1)
            return false;

        bool reusedDeleted =
            (table[firstFree].state == DELETED);

        table[firstFree].key = k;
        table[firstFree].val = v;
        table[firstFree].state = OCCUPIED;

        count++;

        if (reusedDeleted)
            deletedCount--;

        return true;
    }

    void rehash() {

        int oldcap = cap;
        Entry* oldtable = table;

        cap = nextPrime(2 * oldcap);

        table = new Entry[cap];

        for (int i = 0; i < cap; i++)
            table[i].state = EMPTY;

        count = 0;
        deletedCount = 0;

        for (int i = 0; i < oldcap; i++) {

            if (oldtable[i].state == OCCUPIED)
                insertKV(oldtable[i].key, oldtable[i].val);
        }

        delete[] oldtable;
    }

public:

    HashMap() : cap(11), count(0), deletedCount(0) {
        table = new Entry[cap];
    }

    ~HashMap() {
        delete[] table;
    }

    HashMap(const HashMap&) = delete;

    HashMap& operator=(const HashMap&) = delete;

    bool insert(const K& k, const V& v) {

        if (!insertKV(k, v))
            return false;

        if (loadFactor() > 0.75)
            rehash();

        return true;
    }

    V* find(const K& k) {

        int hi = hf(k, cap);

        for (int probes = 0; probes < cap; probes++) {

            if (table[hi].state == EMPTY)
                return nullptr;

            if (table[hi].state == OCCUPIED &&
                table[hi].key == k)
                return &table[hi].val;

            hi = (hi + 1) % cap;
        }

        return nullptr;
    }

    bool remove(const K& k) {

        int hi = hf(k, cap);

        for (int probes = 0; probes < cap; probes++) {

            if (table[hi].state == EMPTY)
                return false;

            if (table[hi].state == OCCUPIED &&
                table[hi].key == k) {

                table[hi].state = DELETED;

                count--;
                deletedCount++;

                return true;
            }

            hi = (hi + 1) % cap;
        }

        return false;
    }

    int capacity() const {
        return cap;
    }

    int size() const {
        return count;
    }
};

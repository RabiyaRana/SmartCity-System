#pragma once
#include <utility>

template <typename T>
class MaxHeap
{
private:
    typedef bool (*Cmp)(T, T);

    T* data;
    int cap;
    int count;
    Cmp above;

    void siftUp(int i)
    {
        while (i > 0)
        {
            int parent = (i - 1) / 2;

            if (!above(data[i], data[parent]))
                break;

            std::swap(data[i], data[parent]);

            i = parent;
        }
    }

    void siftDown(int i)
    {
        while (true)
        {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;

            if (left < count && above(data[left], data[best]))
                best = left;

            if (right < count && above(data[right], data[best]))
                best = right;

            if (best == i)
                break;

            std::swap(data[i], data[best]);

            i = best;
        }
    }

    void resize()
    {
        int newCap = cap * 2;

        T* newData = new T[newCap];

        for (int i = 0; i < count; ++i)
            newData[i] = data[i];

        delete[] data;

        data = newData;
        cap = newCap;
    }

public:
    explicit MaxHeap(Cmp c)
    {
        cap = 16;
        count = 0;
        above = c;

        data = new T[cap];
    }

    ~MaxHeap()
    {
        delete[] data;
    }

    MaxHeap(const MaxHeap&) = delete;
    MaxHeap& operator=(const MaxHeap&) = delete;

    void insert(T value)
    {
        if (count == cap)
            resize();

        data[count] = value;

        siftUp(count);

        ++count;
    }

    T peek() const
    {
        if (count == 0)
            return T();

        return data[0];
    }

    T extractMax()
    {
        if (count == 0)
            return T();

        T maximum = data[0];

        data[0] = data[count - 1];

        --count;

        if (count > 0)
            siftDown(0);

        return maximum;
    }

    void removeById(int id)
    {
        int pos = -1;

        for (int i = 0; i < count; ++i)
        {
            if (data[i]->id == id)
            {
                pos = i;
                break;
            }
        }

        if (pos == -1)
            return;

        data[pos] = data[count - 1];

        --count;

        if (pos < count)
        {
            if (pos > 0 && above(data[pos], data[(pos - 1) / 2]))
                siftUp(pos);
            else
                siftDown(pos);
        }
    }

    int size() const
    {
        return count;
    }
}; menay yeh code likha hai dekho yeh sahi hai ?
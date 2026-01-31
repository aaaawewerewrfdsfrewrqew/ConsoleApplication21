#include <iostream>
#include <initializer_list>
using namespace std;

template <typename T>
class Array
{
    T* arr;
    int size;

public:
    Array() : arr(nullptr), size(0) {}

    Array(int size) : size(size)
    {
        arr = new T[size]{};
    }

    Array(const initializer_list<T>& list)
    {
        size = list.size();
        arr = new T[size];
        int i = 0;
        for (const T& el : list)
            arr[i++] = el;
    }

    void FillArray(const initializer_list<T>& list)
    {
        delete[] arr;
        size = list.size();
        arr = new T[size];
        int i = 0;
        for (const T& el : list)
            arr[i++] = el;
    }

    int GetSize() const
    {
        return size;
    }

    T& operator[](int index)
    {
        return arr[index];
    }

    const T& operator[](int index) const
    {
        return arr[index];
    }

    void Print() const
    {
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";
        cout << endl;
    }

    ~Array()
    {
        delete[] arr;
    }
};

template <typename T>
T FindMax(const Array<T>& arr)
{
    T max = arr[0];
    for (int i = 1; i < arr.GetSize(); i++)
        if (arr[i] > max)
            max = arr[i];
    return max;
}

template <typename T>
T FindMin(const Array<T>& arr)
{
    T min = arr[0];
    for (int i = 1; i < arr.GetSize(); i++)
        if (arr[i] < min)
            min = arr[i];
    return min;
}

template <typename T>
void Sort(Array<T>& arr)
{
    for (int i = 0; i < arr.GetSize() - 1; i++)
    {
        for (int j = 0; j < arr.GetSize() - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                T temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

template <typename T>
int BinarySearch(const Array<T>& arr, const T& value)
{
    int left = 0;
    int right = arr.GetSize() - 1;

    while (left <= right)
    {
        int mid = (left + right) / 2;

        if (arr[mid] == value)
            return mid;
        else if (arr[mid] < value)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return -1;
}

template <typename T>
void Replace(Array<T>& arr, int index, const T& value)
{
    if (index >= 0 && index < arr.GetSize())
        arr[index] = value;
}

int main()
{
    Array<int> arr = { 10, 3, 7, 1, 9, 5 };

    cout << "Initial array: ";
    arr.Print();

    cout << "Max: " << FindMax(arr) << endl;
    cout << "Min: " << FindMin(arr) << endl;

    Sort(arr);
    cout << "Sorted array: ";
    arr.Print();

    int index = BinarySearch(arr, 7);
    cout << "Index of 7: " << index << endl;

    Replace(arr, 2, 100);
    cout << "After replace: ";
    arr.Print();

    return 0;
}
#include <iostream>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <cmath>
#include <type_traits>

using namespace std;

template <typename ElementType>
class CustomArray {
private:
    ElementType* elements;
    int capacity;
    
public:
    CustomArray(int initialCapacity) : capacity(initialCapacity) {
        if (capacity <= 0) {
            throw invalid_argument("Capacity must be greater than zero");
        }
        elements = new ElementType[capacity];
        for (int i = 0; i < capacity; i++) {
            elements[i] = ElementType();
        }
    }
    
    CustomArray(const CustomArray& source) : capacity(source.capacity) {
        elements = new ElementType[capacity];
        for (int i = 0; i < capacity; i++) {
            elements[i] = source.elements[i];
        }
    }
    
    virtual ~CustomArray() {
        delete[] elements;
    }
    
    friend ostream& operator<<(ostream& output, const CustomArray<ElementType>& arr) {
        output << "[" << arr.capacity << "] { ";
        for (int i = 0; i < arr.capacity; i++) {
            output << arr.elements[i];
            if (i < arr.capacity - 1) output << " | ";
        }
        output << " }";
        return output;
    }
    
    void assignElement(int position, const ElementType& newValue) {
        if (position < 0 || position >= capacity) {
            throw out_of_range("Position " + to_string(position) +
                              " invalid. Valid range: 0 to " +
                              to_string(capacity-1));
        }
        
        elements[position] = newValue;
    }
    
    template<typename U = ElementType>
    typename enable_if<is_arithmetic<U>::value>::type
    assignWithLimits(int position, const U& newValue, U lowerBound, U upperBound) {
        if (position < 0 || position >= capacity) {
            throw out_of_range("Position " + to_string(position) +
                              " invalid. Valid range: 0 to " +
                              to_string(capacity-1));
        }
        
        if (newValue < lowerBound || newValue > upperBound) {
            throw invalid_argument("Value exceeds permitted limits");
        }
        
        elements[position] = newValue;
    }
    
    template<typename U = ElementType>
    typename enable_if<is_arithmetic<U>::value>::type
    assignWithLimits(int position, const U& newValue) {
        assignWithLimits(position, newValue, -100, 100);
    }
    
    ElementType retrieveElement(int position) const {
        if (position < 0 || position >= capacity) {
            throw out_of_range("Position " + to_string(position) +
                              " invalid. Valid range: 0 to " +
                              to_string(capacity-1));
        }
        return elements[position];
    }
    
    void insertAtEnd(const ElementType& newValue) {
        int updatedCapacity = capacity + 1;
        ElementType* updatedElements = new ElementType[updatedCapacity];
        
        for (int i = 0; i < capacity; i++) {
            updatedElements[i] = elements[i];
        }
        
        updatedElements[capacity] = newValue;
        
        delete[] elements;
        elements = updatedElements;
        capacity = updatedCapacity;
    }
    
    int currentSize() const {
        return capacity;
    }
    
    template<typename U = ElementType>
    typename enable_if<is_arithmetic<U>::value, double>::type
    computeDistance(const CustomArray<ElementType>& otherArray) const {
        if (capacity != otherArray.capacity) {
            throw invalid_argument("Arrays must have identical dimensions");
        }
        
        double total = 0.0;
        for (int i = 0; i < capacity; i++) {
            double difference = static_cast<double>(elements[i]) - 
                               static_cast<double>(otherArray.elements[i]);
            total += difference * difference;
        }
        
        return sqrt(total);
    }
    
    template<typename U = ElementType>
    typename enable_if<!is_arithmetic<U>::value, double>::type
    computeDistance(const CustomArray<ElementType>& otherArray) const {
        throw bad_typeid();
    }
    
    CustomArray& operator=(const CustomArray& source) {
        if (this != &source) {
            delete[] elements;
            capacity = source.capacity;
            elements = new ElementType[capacity];
            for (int i = 0; i < capacity; i++) {
                elements[i] = source.elements[i];
            }
        }
        return *this;
    }
};

int main() {
    try {
        cout << "1. Integer array demonstration" << endl;
        CustomArray<int> numbers(4);
        
        numbers.assignWithLimits(0, 15);
        numbers.assignWithLimits(1, -75);
        numbers.assignWithLimits(2, 95);
        numbers.assignWithLimits(3, 42);
        
        cout << "Numbers: " << numbers << endl;
        
        try {
            cout << "\nTrying to assign 250 (beyond limit):" << endl;
            numbers.assignWithLimits(2, 250);
        } catch (const invalid_argument& e) {
            cout << "Error: " << e.what() << endl;
        }
        
        cout << "\n2. Floating-point array demonstration" << endl;
        CustomArray<float> floats(3);
        
        floats.assignWithLimits(0, 25.5f, -50.0f, 50.0f);
        floats.assignWithLimits(1, -12.3f, -50.0f, 50.0f);
        floats.assignWithLimits(2, 49.9f, -50.0f, 50.0f);
        
        cout << "Floats: " << floats << endl;
        
        cout << "\n3. Character array demonstration" << endl;
        CustomArray<char> letters(4);
        
        letters.assignElement(0, 'X');
        letters.assignElement(1, 'Y');
        letters.assignElement(2, 'Z');
        letters.assignElement(3, 'W');
        
        cout << "Letters: " << letters << endl;
        
        cout << "\n4. Text array demonstration" << endl;
        CustomArray<string> words(3);
        
        words.assignElement(0, "First");
        words.assignElement(1, "Second");
        words.assignElement(2, "Third");
        
        cout << "Words: " << words << endl;
        
        cout << "\n5. Euclidean distance calculation" << endl;
        
        CustomArray<int> vectorA(4);
        CustomArray<int> vectorB(4);
        
        vectorA.assignWithLimits(0, 2);
        vectorA.assignWithLimits(1, 4);
        vectorA.assignWithLimits(2, 6);
        vectorA.assignWithLimits(3, 8);
        
        vectorB.assignWithLimits(0, 1);
        vectorB.assignWithLimits(1, 3);
        vectorB.assignWithLimits(2, 5);
        vectorB.assignWithLimits(3, 7);
        
        cout << "Vector A: " << vectorA << endl;
        cout << "Vector B: " << vectorB << endl;
        
        double separation = vectorA.computeDistance(vectorB);
        cout << "Separation distance: " << separation << endl;
        
        cout << "\n6. Error scenarios for distance" << endl;
        
        CustomArray<int> mismatched(3);
        mismatched.assignWithLimits(0, 10);
        mismatched.assignWithLimits(1, 20);
        mismatched.assignWithLimits(2, 30);
        
        try {
            cout << "Calculating distance with size mismatch..." << endl;
            separation = vectorA.computeDistance(mismatched);
        } catch (const invalid_argument& e) {
            cout << "Calculation failed: " << e.what() << endl;
        }
        
        cout << "\n7. Array modifications and duplication" << endl;
        CustomArray<int> baseArray(2);
        baseArray.assignWithLimits(0, 33);
        baseArray.assignWithLimits(1, 66);
        
        cout << "Base array: " << baseArray << endl;
        
        baseArray.insertAtEnd(99);
        cout << "After appending 99: " << baseArray << endl;
        
        CustomArray<int> duplicateArray = baseArray;
        cout << "Duplicate: " << duplicateArray << endl;
        
        duplicateArray.insertAtEnd(111);
        cout << "Duplicate after adding 111: " << duplicateArray << endl;
        cout << "Base remains: " << baseArray << endl;
        
    } catch (const exception& e) {
        cout << "Program encountered an issue: " << e.what() << endl;
    }
    
    return 0;
}
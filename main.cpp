#include <iostream>
#include "IntegerArray.h"

using namespace std;

int main()
{
    try
    {
        // Declare an array with 10 elements
        IntegerArray array(10);

        // Fill the array with numbers 1 through 10
        for (int i{ 0 }; i < 10; ++i)
            array[i] = i + 1;

        // Resize the array to 8 elements
        array.resize(8);

        // Insert the number 20 before element with index 5
        array.insertBefore(20, 5);

        // Remove the element with index 3
        array.remove(3);

        // Add 30 and 40 to the end and beginning
        array.insertAtEnd(30);
        array.insertAtBeginning(40);

        // Tests for copy constructor and assignment operator
        {
            IntegerArray b{ array };
            b = array;
            b = b;
            array = array;
        }

        // Print out all the numbers
        for (int i{ 0 }; i < array.getLength(); ++i)
            cout << array[i] << ' ';

        cout << '\n';
    }
    catch (const bad_range& e)
    {
        cout << "Range error: " << e.what() << endl;
    }
    catch (const bad_length& e)
    {
        cout << "Length error: " << e.what() << endl;
    }
    catch (const exception& e)
    {
        cout << "Unexpected error: " << e.what() << endl;
    }

    return 0;
}

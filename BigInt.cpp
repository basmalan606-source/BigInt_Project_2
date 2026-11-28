#include <iostream>
#include <cstdint>
#include <string>
using namespace std;

class BigInt {
    string number;    // Stores the number as a string
    bool isNegative;  // True if number is negative

    // Remove unnecessary leading zeros from the number string
    void removeLeadingZeros() {
        int count = 0;
        int l = number.size();
        for (int i = 0; i < l; i++)
        {
            if( number[i] == '0')
            {
                count += 1;
            }
            else
            {
                number=number.erase(0, count);
                break;
            }
        }
        if(count == l)
            {
                number = "0";
                isNegative = false;
            }
    }

    // Compare absolute values of two BigInts (ignore signs)
    // Returns: 1 if |this| > |other|, 0 if equal, -1 if |this| < |other|
    int compareMagnitude(const BigInt& other) const {
        if (number.size() > other.number.size())
        {
            return 1;
        }
        else if (number.size() < other.number.size())
        {
            return -1;
        }

        for(int i = 0; i < number.size(); i++)
        {
            if (number[i] > other.number[i])
            {
                return 1;
            }
            else if (number[i] < other.number[i])
            {
                return -1;
            }   
        }
        return 0;
    }

public:
    // Default constructor - initialize to zero
    BigInt() {
        number = "0";
        isNegative = false;
    }

    // Constructor from 64-bit integer
    BigInt(int64_t value) {
        if( value < 0)
        {
            isNegative = true;
        }
        else
        {
            isNegative = false;
        }
        
        uint64_t magnitude;
        if(isNegative)
        {
        //converting to uint64_t and subtracting it from unsigned 
        // zero gives its positive magnitude through unsigned arithmetic.
            magnitude = 0 - static_cast<uint64_t>(value);  
        }
        else
        {
            magnitude =static_cast<uint64_t>(value);
        }
        number = to_string(magnitude);
    }

    // Constructor from string representation
    BigInt(const string& str) {
        number= str;
        if(number[0] == '-')
        {
            isNegative = true;
            number.erase(0, 1);
        }
        else
        {
            isNegative = false;
        }
        removeLeadingZeros();
    }

    // Copy constructor
    BigInt(const BigInt& other) {
        number = other.number;
        isNegative = other.isNegative;
    }

    // Destructor
    ~BigInt() {
    
    }

    // Assignment operator
    BigInt& operator=(const BigInt& other) {
        if (this == &other)
        return *this;
        
        number = other.number;
        isNegative = other.isNegative;
        return *this;
    }

    // Unary negation operator (-x)
    BigInt operator-() const {
        BigInt result = *this;
        if (result.number != "0"){
            result.isNegative = !result.isNegative;
        }
        
        return result;
    }

    // Unary plus operator (+x)
    BigInt operator+() const {
        BigInt result = *this;
        return result;
    }

    // Addition assignment operator (x += y)
    BigInt& operator+=(const BigInt& other) {
        if (isNegative == other.isNegative) {
            int carry = 0;
            int i = number.length() - 1;
            int j = other.number.length() - 1;
            string result = "";

            while (i >= 0 || j >= 0 || carry) {
                int sum = carry;

                if (i >= 0) {
                    sum += number[i] - '0';
                    i--;
                }

                if (j >= 0) {
                    sum += other.number[j] - '0';
                    j--;
                }

                result = char(sum % 10 + '0') + result;
                carry = sum / 10;
            }
            number = result;
        }
        else {
            int cmp = compareMagnitude(other);
            if (cmp == 0) {
                number = "0";
                isNegative = false;
            }
            else {
                string result = "";
                int borrow = 0;
                if (cmp > 0) {
                    int i = number.length() - 1;
                    int j = other.number.length() - 1;
                    while (i >= 0) {
                        int sub = (number[i] - '0') - borrow;

                        if (j >= 0) {
                            sub -= other.number[j] - '0';
                        }

                        if (sub < 0) {
                            sub += 10;
                            borrow = 1;
                        }
                        else {
                            borrow = 0;
                        }
                        result = char(sub + '0') + result;
                        i--;
                        j--;
                    }
                }
                else {
                    int i = other.number.length() - 1;
                    int j = number.length() - 1;
                    while (i >= 0) {
                        int sub = (other.number[i] - '0') - borrow;
                        if (j >= 0) {
                            sub -= number[j] - '0';
                        }
                        if (sub < 0) {
                            sub += 10;
                            borrow = 1;
                        }
                        else {
                            borrow = 0;
                        }
                        result = char(sub + '0') + result;
                        i--;
                        j--;
                    }
                    isNegative = other.isNegative;
                }
                number = result;
            }
        }
        removeLeadingZeros();
        return *this;
    }

    // Subtraction assignment operator (x -= y)
    BigInt& operator-=(const BigInt& other) {
        BigInt temp = other;
        temp.isNegative = !temp.isNegative;
        if (temp.number == "0") {
            temp.isNegative = false;
        }
        *this += temp;
        return *this;
    }

    // Multiplication assignment operator (x *= y)
    BigInt& operator*=(const BigInt& other) {
        string result(number.length() + other.number.length(), '0');
        for (int i = number.length() - 1; i >= 0; i--) {
            for (int j = other.number.length() - 1; j >= 0; j--) {
                int mul = (number[i] - '0') * (other.number[j] - '0');
                int sum = mul + (result[i + j + 1] - '0');

                result[i + j + 1] = sum % 10 + '0';
                result[i + j] += sum / 10;
            }
        }
        number = result;
        isNegative = (isNegative != other.isNegative);
        removeLeadingZeros();
        return *this;
    }

    // Division assignment operator (x /= y)
    BigInt& operator/=(const BigInt& other) {
        if (other.number == "0") {
            throw runtime_error("Division by zero");
        }
        bool sign = (isNegative != other.isNegative);
        string remainder = "0";
        string quotient = "";

        for (int i = 0; i < number.length(); i++) {
            if (remainder == "0") {
                remainder = number.substr(i, 1);
            }
            else {
                remainder += number[i];
            }
            while (remainder.length() > 1 && remainder[0] == '0') {
                remainder.erase(0, 1);
            }

            int count = 0;

            while (remainder.length() > other.number.length() ||
                (remainder.length() == other.number.length() &&
                    remainder >= other.number)) {

                int borrow = 0;
                int j = remainder.length() - 1;
                int k = other.number.length() - 1;

                while (j >= 0) {
                    int digit1 = remainder[j] - '0' - borrow;
                    int digit2 = 0;
                    if (k >= 0) {
                        digit2 = other.number[k] - '0';
                    }

                    if (digit1 < digit2) {
                        digit1 += 10;
                        borrow = 1;
                    }
                    else {
                        borrow = 0;
                    }
                    remainder[j] = digit1 - digit2 + '0';
                    j--;
                    k--;
                }

                while (remainder.length() > 1 && remainder[0] == '0') {
                    remainder.erase(0, 1);
                }

                count++;
            }

            quotient += (char)(count + '0');
        }

        number = quotient.empty() ? "0" : quotient;
        isNegative = sign;
        removeLeadingZeros();
        return *this;
    }

    // Modulus assignment operator (x %= y)
    BigInt& operator%=(const BigInt& other) {
        if (other.number == "0") {
            throw runtime_error("Division by zero");
        }
        bool sign = isNegative;
        string remainder = "0";

        for (int i = 0; i < number.length(); i++) {
            if (remainder == "0") {
                remainder = number.substr(i, 1);
            }
            else
                remainder += number[i];

            while (remainder.length() > 1 && remainder[0] == '0')
                remainder.erase(0, 1);

            while (remainder.length() > other.number.length() ||
                (remainder.length() == other.number.length() &&
                    remainder >= other.number)) {

                int borrow = 0;
                int j = remainder.length() - 1;
                int k = other.number.length() - 1;

                while (j >= 0) {
                    int digit1 = remainder[j] - '0' - borrow;
                    int digit2 = 0;
                    if (k >= 0) {
                        digit2 = other.number[k] - '0';
                    }

                    if (digit1 < digit2) {
                        digit1 += 10;
                        borrow = 1;
                    }
                    else {
                        borrow = 0;
                    }
                    remainder[j] = digit1 - digit2 + '0';
                    j--;
                    k--;
                }
                while (remainder.length() > 1 && remainder[0] == '0')
                    remainder.erase(0, 1);
            }
        }
        number = remainder;
        isNegative = sign;
        removeLeadingZeros();
        return *this;
    }

    // Pre-increment operator (++x)
    BigInt& operator++() {
        *this += BigInt(1);
        return *this;
    }

    // Post-increment operator (x++)
    BigInt operator++(int) {
        BigInt temp;
        temp = *this;
        *this += BigInt(1);
        return temp;
    }

    // Pre-decrement operator (--x)
    BigInt& operator--() {
        *this -= BigInt(1);
        return *this;
    }

    // Post-decrement operator (x--)
    BigInt operator--(int) {
        BigInt temp;
        temp = *this;
        --(*this);
        return temp;
    }

    // Convert BigInt to string representation
    string toString() const {
        if (isNegative && number != "0") {
            return "-" + number;
        }
        return number;
    }

    // Output stream operator (for printing)
    friend ostream& operator<<(ostream& os, const BigInt& num) {
        if (num.isNegative && num.number != "0"){
            os << "-";
            }
        os << num.number;
        return os;
    }

    // Input stream operator (for reading from input)
    friend istream& operator>>(istream& is, BigInt& num) {
        string str;
        if (is >> str) {
            BigInt temp(str);
            num = temp;
        }
        return is;
    }

    // Friend declarations for comparison operators
    friend bool operator==(const BigInt& lhs, const BigInt& rhs);
    friend bool operator<(const BigInt& lhs, const BigInt& rhs);
};

// Binary addition operator (x + y)
BigInt operator+(BigInt lhs, const BigInt& rhs) {
    BigInt result;
    result = lhs;
    result += rhs;
    return result;
}

// Binary subtraction operator (x - y)
BigInt operator-(BigInt lhs, const BigInt& rhs) {
    BigInt result;
    result = lhs;
    result -= rhs;
    return result;
}

// Binary multiplication operator (x * y)
BigInt operator*(BigInt lhs, const BigInt& rhs) {
    BigInt result;
    result = lhs;
    result *= rhs;
    return result;
}

// Binary division operator (x / y)
BigInt operator/(BigInt lhs, const BigInt& rhs) {
    BigInt result;
    result = lhs;
    result /= rhs;
    return result;
}

// Binary modulus operator (x % y)
BigInt operator%(BigInt lhs, const BigInt& rhs) {
    BigInt result;
    result = lhs;
    result %= rhs;
    return result;
}

// Equality comparison operator (x == y)
bool operator==(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.isNegative != rhs.isNegative) {
        return false;
    }
    if (lhs.number == rhs.number) {
        return true;
    }
    return false;
}

// Inequality comparison operator (x != y)
bool operator!=(const BigInt& lhs, const BigInt& rhs) {
    if (lhs == rhs) {
        return false;
    }
    return true;
}

// Less-than comparison operator (x < y)
bool operator<(const BigInt& lhs, const BigInt& rhs) {
    if(lhs.isNegative != rhs.isNegative) {
        if (lhs.isNegative)
            return true;
        return false;
    }
    int cmp = lhs.compareMagnitude(rhs);
    if (lhs.isNegative && cmp > 0) {
        return true;
    }
    if (!lhs.isNegative && cmp < 0) {
        return true;
    }
    return false;
}

// Less-than-or-equal comparison operator (x <= y)
bool operator<=(const BigInt& lhs, const BigInt& rhs) {
    if (lhs < rhs || lhs == rhs) {
        return true;
    }
    return false;
}

// Greater-than comparison operator (x > y)
bool operator>(const BigInt& lhs, const BigInt& rhs) {
    if (rhs < lhs) {
        return true;
    }
    return false;
}

// Greater-than-or-equal comparison operator (x >= y)
bool operator>=(const BigInt& lhs, const BigInt& rhs) {
    if (lhs < rhs) {
        return false;
    }
    return true;
}

int main() {
    cout << "=== BigInt Class Test Program ===" << endl << endl;
    cout << "NOTE: All functions are currently empty." << endl;
    cout << "Your task is to implement ALL the functions above." << endl;
    cout << "The tests below will work once you implement them correctly." << endl << endl;
    
    // Test 1: Constructors and basic output
    cout << "1. Constructors and output:" << endl;
    BigInt a(12345);              // Should create BigInt from integer
    BigInt b("-67890");           // Should create BigInt from string
    BigInt c("0");                // Should handle zero correctly
    BigInt d = a;                 // Should use copy constructor
    cout << "a (from int): " << a << endl;        // Should print "12345"
    cout << "b (from string): " << b << endl;     // Should print "-67890"
    cout << "c (zero): " << c << endl;            // Should print "0"
    cout << "d (copy of a): " << d << endl << endl; // Should print "12345"

    // Test 2: Arithmetic operations
    cout << "2. Arithmetic operations:" << endl;
    cout << "a + b = " << a + b << endl;          // Should calculate 12345 + (-67890)
    cout << "a - b = " << a - b << endl;          // Should calculate 12345 - (-67890)
    cout << "a * b = " << a * b << endl;          // Should calculate 12345 * (-67890)
    cout << "b / a = " << b / a << endl;          // Should calculate (-67890) / 12345
    cout << "a % 100 = " << a % BigInt(100) << endl << endl; // Should calculate 12345 % 100

    // Test 3: Relational operators
    cout << "3. Relational operators:" << endl;
    cout << "a == d: " << (a == d) << endl;       // Should be true (12345 == 12345)
    cout << "a != b: " << (a != b) << endl;       // Should be true (12345 != -67890)
    cout << "a < b: " << (a < b) << endl;         // Should be false (12345 < -67890)
    cout << "a > b: " << (a > b) << endl;         // Should be true (12345 > -67890)
    cout << "c == 0: " << (c == BigInt(0)) << endl << endl; // Should be true (0 == 0)

    // Test 4: Unary operators and increments
    cout << "4. Unary operators and increments:" << endl;
    cout << "-a: " << -a << endl;                 // Should print "-12345"
    cout << "++a: " << ++a << endl;               // Should increment and print "12346"
    cout << "a--: " << a-- << endl;               // Should print "12346" then decrement
    cout << "a after decrement: " << a << endl << endl; // Should print "12345"

    // Test 5: Large number operations
    cout << "5. Large number operations:" << endl;
    BigInt num1("12345678901234567890");
    BigInt num2("98765432109876543210");
    cout << "Very large addition: " << num1 + num2 << endl;
    cout << "Very large multiplication: " << num1 * num2 << endl << endl;

    // Test 6: Edge cases and error handling
    cout << "6. Edge cases:" << endl;
    BigInt zero(0);
    BigInt one(1);
    try {
        BigInt result = one / zero;               // Should throw division by zero error
        cout << "Division by zero succeeded (unexpected)" << endl;
    } catch (const runtime_error& e) {
        cout << "Division by zero correctly threw error: " << e.what() << endl;
    }
    cout << "Multiplication by zero: " << one * zero << endl;        // Should be "0"
    cout << "Negative multiplication: " << BigInt(-5) * BigInt(3) << endl;  // Should be "-15"
    cout << "Negative division: " << BigInt(-10) / BigInt(3) << endl;       // Should be "-3"
    cout << "Negative modulus: " << BigInt(-10) % BigInt(3) << endl;        // Should be "-1"
    

    return 0;
}
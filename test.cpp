#include "test.h"
#include "math_vector.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

void Test::runTest(const std::string &testName, void (Test::*testFunction)())
{
    try {
        (this->*testFunction)();
        ++passedCount;
        std::cout << "[OK] " << testName << std::endl;
    }
    catch (const std::exception &ex) {
        ++failedCount;
        std::cout << "[FAIL] " << testName << ": " << ex.what() << std::endl;
    }
}

void Test::requireCondition(bool condition, const std::string &message)
{
    if (!condition)
        throw std::runtime_error(message);
}

void Test::testConstructorGetters() {
    m_vector<int> v(5);
    requireCondition(v.get_length() == 5, "length mismatch");

    m_vector<double> v2(0);
    requireCondition(v2.get_length() == 0, "zero length vector failed");
}

void Test::testInitializerListConstructor() {
    m_vector<int> v{1, 2, 3, 4};
    requireCondition(v.get_length() == 4, "wrong size from initializer_list");
    requireCondition(v[0] == 1 && v[1] == 2 && v[2] == 3 && v[3] == 4, "values not correctly initialized");
}

void Test::testCopyConstructorAndAssignment() {
    m_vector<int> original{10, 20, 30};
    m_vector<int> copyCtor(original);
    m_vector<int> copyAssign(0);
    copyAssign = original;

    requireCondition(copyCtor.get_length() == 3, "copy ctor length wrong");
    requireCondition(copyCtor[0] == 10 && copyCtor[2] == 30, "copy ctor values wrong");
    requireCondition(copyAssign[1] == 20, "copy assignment values wrong");
}

void Test::testMoveConstructorAndAssignment() {
    m_vector<int> source{100, 200};
    m_vector<int> movedCtor(std::move(source));
    requireCondition(movedCtor.get_length() == 2, "move ctor length wrong");
    requireCondition(movedCtor[0] == 100 && movedCtor[1] == 200, "move ctor values wrong");
    requireCondition(source.get_length() == 0, "source not emptied after move ctor");

    m_vector<int> source2{5, 6, 7};
    m_vector<int> movedAssign(0);
    movedAssign = std::move(source2);
    requireCondition(movedAssign.get_length() == 3, "move assign length wrong");
    requireCondition(movedAssign[2] == 7, "move assign values wrong");
    requireCondition(source2.get_length() == 0, "source2 not emptied after move assign");
}

void Test::testSetGetElemAndBrackets() {
    m_vector<double> v(3);
    v.set_elem(0, 1.1);
    v.set_elem(1, 2.2);
    v[2] = 3.3;

    requireCondition(v.get_elem(0) == 1.1, "set_elem/get_elem failed at index 0");
    requireCondition(v[1] == 2.2, "operator[] failed at index 1");
    requireCondition(v.get_elem(2) == 3.3, "set_elem via [] then get_elem failed");
}

void Test::testToArray() {
    m_vector<int> v{42, 43, 44};
    int* arr = v.to_array();
    requireCondition(arr != nullptr, "to_array returned nullptr");
    requireCondition(arr[0] == 42 && arr[1] == 43 && arr[2] == 44, "to_array values wrong");
    delete[] arr;
}

void Test::testArithmeticAssignments() {
    m_vector<int> a{10, 20, 30};
    m_vector<int> b{1, 2, 3};

    a += b;
    requireCondition(a[0] == 11 && a[1] == 22 && a[2] == 33, "+= failed");

    a -= b;
    requireCondition(a[0] == 10 && a[1] == 20 && a[2] == 30, "-= failed");

    a *= 2;
    requireCondition(a[0] == 20 && a[1] == 40 && a[2] == 60, "*= failed");

    a /= 2;
    requireCondition(a[0] == 10 && a[1] == 20 && a[2] == 30, "/= failed");
}

void Test::testBinaryOperators() {
    m_vector<int> v1{1, 2, 3};
    m_vector<int> v2{4, 5, 6};

    m_vector<int> sum = v1 + v2;
    requireCondition(sum[0] == 5 && sum[1] == 7 && sum[2] == 9, "vector+vector failed");

    m_vector<int> diff = v1 - v2;
    requireCondition(diff[0] == -3 && diff[1] == -3 && diff[2] == -3, "vector-vector failed");

    m_vector<int> scaled = v1 * 3;
    requireCondition(scaled[0] == 3 && scaled[1] == 6 && scaled[2] == 9, "vector*scalar failed");

    m_vector<int> divided = v1 / 2;
    requireCondition(divided[0] == 0 && divided[1] == 1 && divided[2] == 1, "vector/scalar failed");
}

void Test::testEqualityOperators() {
    m_vector<int> a{1, 2, 3};
    m_vector<int> b{1, 2, 3};
    m_vector<int> c{1, 2, 4};
    m_vector<int> d{1, 2};

    requireCondition(a == b, "identical vectors not equal");
    requireCondition(a != c, "different vectors considered equal");
    requireCondition(a != d, "different lengths considered equal");
}

void Test::testIteratorMethods() {
    m_vector<int> v{10, 20, 30, 40};
    auto it = v.iterator_begin();
    auto end = v.iterator_end();

    int sum = 0;
    while (it != end) {
        sum += *it;
        ++it;
    }
    requireCondition(sum == 100, "iterator sum mismatch");

    it = v.iterator_begin();
    auto& ref = ++it;
    requireCondition(*ref == 20, "prefix increment does not return self reference");
}

void Test::testOutputStreamOperator() {
    m_vector<int> v{5, -2, 7};
    std::ostringstream oss;
    oss << v;
    requireCondition(oss.str() == "[5, -2, 7]", "output operator produced wrong string");
}

void Test::testExceptions() {
    m_vector<int> v(3);
    bool caughtOutOfRange = false;
    bool caughtDivisionByZero = false;
    bool caughtLengthMismatch = false;

    try {
        v.get_elem(5);
    } catch (const std::out_of_range&) {
        caughtOutOfRange = true;
    }
    try {
        v.set_elem(-1, 10);
    } catch (const std::out_of_range&) {
    }

    try {
        v /= 0;
    } catch (const std::invalid_argument&) {
        caughtDivisionByZero = true;
    }

    m_vector<int> v2(2);
    try {
        auto dummy = v + v2;
        (void)dummy;
    } catch (const std::invalid_argument&) {
        caughtLengthMismatch = true;
    }

    requireCondition(caughtOutOfRange, "out_of_range not thrown for invalid index");
    requireCondition(caughtDivisionByZero, "division by zero not caught");
    requireCondition(caughtLengthMismatch, "length mismatch not caught");
}



int Test::runAll() {
    runTest("constructor & get_length", &Test::testConstructorGetters);
    runTest("initializer_list constructor", &Test::testInitializerListConstructor);
    runTest("copy constructor & assignment", &Test::testCopyConstructorAndAssignment);
    runTest("move constructor & assignment", &Test::testMoveConstructorAndAssignment);
    runTest("set_elem / get_elem / operator[]", &Test::testSetGetElemAndBrackets);
    runTest("to_array()", &Test::testToArray);
    runTest("arithmetic assignments (+=, -=, *=, /=)", &Test::testArithmeticAssignments);
    runTest("binary operators (+, -, *, /)", &Test::testBinaryOperators);
    runTest("equality operators (==, !=)", &Test::testEqualityOperators);
    runTest("iterator methods", &Test::testIteratorMethods);
    runTest("output operator <<", &Test::testOutputStreamOperator);
    runTest("exceptions", &Test::testExceptions);

    std::cout << ("-------------------------------------") << std::endl;
    std::cout << ("Total count of tests: ") << passedCount + failedCount << std::endl;
    std::cout << ("Count of passed tests: ") << passedCount << std::endl;
    std::cout << ("Count of failed tests: ") << failedCount << std::endl;
    return failedCount;
}

#ifndef TEST_H
#define TEST_H

#include <string>

class Test
{
public:
    int runAll();

private:
    int passedCount = 0;
    int failedCount = 0;

    void runTest(const std::string &testName, void (Test::*testFunction)());
    static void requireCondition(bool condition, const std::string &message);

    void testConstructorGetters();
    void testInitializerListConstructor();
    void testCopyConstructorAndAssignment();
    void testMoveConstructorAndAssignment();
    void testSetGetElemAndBrackets();
    void testToArray();
    void testArithmeticAssignments();
    void testBinaryOperators();
    void testEqualityOperators();
    void testIteratorMethods();
    void testOutputStreamOperator();
    void testExceptions();
};

#endif // MVECTOR_TESTS_H

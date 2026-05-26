#include "test.h"

int main()
{
    Test test;
    int failures = test.runAll();
    return failures ? 1 : 0;
}

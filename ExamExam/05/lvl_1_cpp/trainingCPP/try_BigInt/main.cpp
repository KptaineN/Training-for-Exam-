#include "Bigint.hpp"

#include <iostream>

int main()
{
    const Bigint a(42);
    Bigint b(21), c, d(1337), e(d);

    std::cout << "a = " << a << std::endl;
    std::cout << "b = " << b << std::endl;
    std::cout << "c = " << c << std::endl;
    std::cout << "d = " << d << std::endl;
    std::cout << "e = " << e << std::endl;

    std::cout << "a + b = " << a + b << std::endl;
    std::cout << "(c += a) = " << (c += a) << std::endl;

    std::cout << "b = " << b << std::endl;
    std::cout << "++b = " << ++b << std::endl;
    std::cout << "b++ = " << b++ << std::endl;

    std::cout << "(b << 10) + 42 = " << ((b << 10) + 42) << std::endl;
    std::cout << "(d <<= 4) = " << (d <<= 4) << std::endl;
    std::cout << "(d >>= 2) = " << (d >>= (const Bigint)2) << std::endl;

    std::cout << "a =" << a << std::endl;
    std::cout << "d =" << d << std::endl;

    std::cout << "(d < a) = " << (d < a) << std::endl;
    std::cout << "(d <= a) = " << (d <= a) << std::endl;
    std::cout << "(d > a) = " << (d > a) << std::endl;
    std::cout << "(d >= a) = " << (d >= a) << std::endl;
    std::cout << "(d == a) = " << (d == a) << std::endl;
    std::cout << "(d != a) = " << (d != a) << std::endl;
}
/*
int main(void)
{
	const Bigint a(42);
	Bigint b(21), c, d(1337), e(d);

	// base test
	std::cout << "a = " << a << std::endl;
	std::cout << "b = " << b << std::endl;
	std::cout << "c = " << c << std::endl;
	std::cout << "d = " << d << std::endl;
	std::cout << "e = " << e << std::endl;

	std::cout << "a + b = " << a + b << std::endl;
	std::cout << "a + c = " << a + c << std::endl;
	std::cout << "(c += a) = " << (c += a) << std::endl;

	std::cout << "b = " << b << std::endl;
	std::cout << "++b = " << ++b << std::endl;
	std::cout << "b++ = " << b++ << std::endl;

	// b = 23, b << 10 -> 23000000000 + 42 = 23000000042
	std::cout << "(b << 10) + 42 = " << ((b << 10) + 42) << std::endl;
	std::cout << "(d <<= 4) = " << (d <<= 4) << ", d: " << d << std::endl;
	std::cout << "(d >>= 2) = " << (d >>= (const Bigint)2) << ", d: " << d << std::endl;

	std::cout << "a = " << a << std::endl; // a = 42
	std::cout << "d = " << d << std::endl; // d = 5348

	std::cout << "(d < a) = " << (d < a) << std::endl; // (d < a) = 0
	std::cout << "(d > a) = " << (d > a) << std::endl; // (d > a) = 1
	std::cout << "(d == d) = " << (d == d) << std::endl; // (d == d) = 1
	std::cout << "(d != a) = " << (d != a) << std::endl; // (d != a) = 1
	std::cout << "(d <= a) = " << (d <= a) << std::endl; // (d <= a) = 0
	std::cout << "(d >= a) = " << (d >= a) << std::endl; // (d >= a) = 1

	// extra
	Bigint x(12345678); Bigint y(5);
	std::cout << "(x << y) = " << (x << y) << ", x: " << x << ", y: " << y << std::endl;
	std::cout << "(x >>= y) = " << (x >>= y) << ", x: " << x << ", y: " << y << std::endl;
	std::cout << "(x >= y) = " << (x >= y) << ", x: " << x << ", y: " << y << std::endl;

	std::cout << "x= " << (x <<= 5) << ", y= " << (y <<= 12) << std::endl;
	std::cout << "(x >= y) = " << (x >= y) << ", x: " << x << ", y: " << y << std::endl;

	return (0);
}*/


/*


I found the direct causes: name shadowing in addition, a wrong index in digit extraction, missing header for std::reverse, and a postfix increment return type mismatch. I’ll patch these first, then rebuild to catch any remaining C++98 issues.

Edited
Bigint.cpp+7-6
I’ve applied the core arithmetic fixes; next I’m compiling to surface the next exact compiler errors and finish the C++98 cleanup.

Updated Bigint.cpp and ran command
I fixed the postfix operator signature mismatch; I’ll rebuild now to confirm whether anything else in strict C++98 mode still blocks compilation.

Executed command and reviewed content file
Compilation moved past your original Bigint.cpp errors, and now the remaining blockers are C++98 header issues plus shift operators used with Bigint operands in your test main. I’ll add C++98-safe overloads/conversion helpers so your existing main usage compiles unchanged.

Modified 2 files
I’ve added C++98-compatible Bigint-based shift overloads and the required headers; next step is a full rebuild to confirm your project compiles end to end.

Executed command in terminal
Ran ./Bigint | head -n 20
Build is now successful in C++98 mode. I’ll quickly check memory scope once, then summarize exactly what changed and why.

Reviewed memory file and summarized final changes
Yes, this is now fixed while staying in C++98.

Build status:

make succeeds with -std=c++98 and -Werror.
What I changed:

Fixed shadowing and wrong member access in Bigint.cpp inside operator+:
Renamed local string refs to avoid shadowing function parameters.
Corrected digit indexing bug from s2[i] to the correct right-hand index.
Added missing include for std::reverse in Bigint.cpp:
Included algorithm.
Fixed postfix increment signature mismatch in Bigint.cpp:
Changed definition from returning reference to returning value, matching declaration.
Added proper stream include in Bigint.hpp:
Included iostream so ostream/cout usage compiles cleanly.
Added C++98-compatible shift overloads taking Bigint as shift count to match your existing main usage:
Declarations in Bigint.hpp
Implementations in Bigint.cpp
Added safe conversion helper from Bigint string to int (clamped to INT_MAX).
Why this solved your errors:

The original operator+ errors came from reusing parameter names as local variables.
The reverse error came from missing algorithm include.
The operator++(int) error came from declaration/definition return-type mismatch.
Additional compile blockers appeared next in your main usage of shifts with Bigint operands and missing stream headers; those are now addressed without changing your C++ standard.
Note:

I attempted to run the executable for a quick runtime check, but that run was skipped, so I only validated compilation.
*/
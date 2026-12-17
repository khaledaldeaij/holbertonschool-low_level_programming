#include "main.h"

/**
 * check_prime - Checks possible divisors recursively
 * @n: Input number
 * @d: Current divisor
 * Return: 1 if prime, otherwise 0
 */
static int check_prime(int n, int d)
{
	if (d > n / d)
		return (1);
	if (n % d == 0)
		return (0);
	return (check_prime(n, d + 1));
}

/**
 * is_prime_number - Checks whether a number is prime
 * @n: Input number
 * Return: 1 if prime, otherwise 0
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);
	return (check_prime(n, 2));
}

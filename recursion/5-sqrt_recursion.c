#include "main.h"

/**
 * find_root - Searches for an integer square root
 * @n: Input number
 * @low: Lower bound
 * @high: Upper bound
 * Return: Square root or -1
 */
static int find_root(int n, int low, int high)
{
	int mid;

	if (low > high)
		return (-1);
	mid = low + (high - low) / 2;
	if (mid == n / mid && n % mid == 0)
		return (mid);
	if (mid > n / mid)
		return (find_root(n, low, mid - 1));
	return (find_root(n, mid + 1, high));
}

/**
 * _sqrt_recursion - Returns the natural square root
 * @n: Input number
 * Return: Square root or -1
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);
	if (n < 2)
		return (n);
	return (find_root(n, 1, n / 2));
}

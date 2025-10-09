/**
 * This file implements parallel mergesort.
 */

#include <stdio.h>
#include <string.h> /* for memcpy */
#include <stdlib.h> /* for malloc */
#include <pthread.h>
#include "mergesort.h"

int MIN_SIZE = 1e6;

/* this function will be called by mergesort() and also by parallel_mergesort(). */
void merge(int leftstart, int leftend, int rightstart, int rightend)
{
	int i = leftstart;
	int j = rightstart;
	int k = leftstart;

	while (i <= leftend && j <= rightend)
	{
		if (A[i] <= A[j])
			B[k++] = A[i++];
		else
			B[k++] = A[j++];
	}

	while (i <= leftend)
		B[k++] = A[i++];

	while (j <= rightend)
		B[k++] = A[j++];

	memcpy(A + leftstart, B + leftstart, (k - leftstart) * sizeof(int));
}

/* this function will be called by parallel_mergesort() as its base case. */
void my_mergesort(int l, int r)
{
	if (l >= r)
		return;

	int m = l + (r - l) / 2;
	my_mergesort(l, m);
	my_mergesort(m + 1, r);
	merge(l, m, m + 1, r);
}

/* this function will be called by the testing program. */
void *parallel_mergesort(void *arg)
{
	struct argument *a = (struct argument *)arg;
	int l = a->left;
	int r = a->right;
	int level = a->level;

	if (l >= r)
	{
		return NULL;
	}

	int m = l + (r - l) / 2;

	if (level < cutoff && (r - l + 1) >= MIN_SIZE)
	{
		pthread_t th[2];
		struct argument *args[2] = {buildArgs(l, m, level + 1), buildArgs(m + 1, r, level + 1)};
		for(int i = 0; i < 2; i++) {
			if (pthread_create(&th[i], NULL, parallel_mergesort, args[i])) {
				perror("Failed to create thread");
				exit(1);
			}
		}
		for (int i = 0; i < 2; i++) {
			if (pthread_join(th[i], NULL)) {
				perror("Failed to join thread");
				exit(1);
			}
		}
		merge(l, m, m + 1, r);
	}
	else
	{
		my_mergesort(l, r);
	}
	return NULL;
}

/* we build the argument for the parallel_mergesort function. */
struct argument *buildArgs(int l, int r, int level)
{
	struct argument *arg = malloc(sizeof(struct argument));
	arg->left = l;
	arg->right = r;
	arg->level = level;
	return arg;
}

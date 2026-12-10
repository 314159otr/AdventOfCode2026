#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../shared.h"

void insert(int* array, int n) {
	for(int i = 0; i < 4; i++) {
		if (array[i] == 0) {
			array[i] = n;
			return;
		}
	}
}

int getCommon(int** ids, int prevUp, int current, int used) {
	for(int i = 0; i < 4; i++) {
		if (ids[prevUp][i] == used)
		{
			continue;
		}
		for(int j = 0; j < 4; j++) {
			if(ids[prevUp][i] == ids[current][j]) {
				return ids[prevUp] [i];
			}
		}
	}
	return 0;
}

int getNext(int** ids, int prev, int up, int current) {
	for(int i = 0; i < 4; i++) {
		if(ids[current][i] != prev && ids[current][i] != up && ids[current][i] != 0) {
			return ids[current][i];
		}
	}
	return 0;
}

int getUp(int** ids, int left, int down, int right, int middle) {
	for(int i = 0; i<4;i++){
		if (ids[middle][i] == left || ids[middle][i] == right || ids[middle][i] == down) {
			continue;
		}
		return ids[middle][i];
	}
	return 0;
}

int main() {
	int n_ids = 1681;
	size_t input_len = 0;
	char* input = read_file("input.txt", &input_len);
	if (!input) {
		return 1;
	}

	int** ids = malloc((n_ids + 1) * sizeof(int*));
	if (!ids) {
		return 1;
	}
	for(int i = 0; i <= n_ids; i++) {
		ids[i] = malloc(4 * sizeof(int));
		if (!ids[i]) {
			return 1;
		}
	}

	for(int i = 0; i <= n_ids; i++) {
		for(int j = 0; j < 4; j++) {
			ids[i][j] = 0;
		}
	}
	int step = 1;
	int id = 0;
	int id2 = 2;
	int factor = 10;
	for(int i = 0; i <= (int)input_len; i++) {
		if (input[i] == '-') {
			step = 2;
			id2 = 0;
			continue;
		}
		if(input[i] == '\n' || input[i] == '\0') {
			insert(ids[id], id2);
			insert(ids[id2], id);
			step = 1;
			id = 0;
			continue;
		}
		if (input[i] == ',') {
			insert(ids[id], id2);
			insert(ids[id2], id);
			id2 = 0;
			continue;
		}
		if (step == 1) {
			id = (id * factor) + (input[i] - '0');
		}
		if (step == 2) {
			id2 = (id2 * factor) + (input[i] - '0');
		}
	}

	int corner = 0;
	for(int i = 1; i <= n_ids; i++) {
		if(ids[i][2] == 0) { // ids[i] = {5,9,0,0}
			corner = i;
			break;
		}
	}

	int leftUp = ids[corner][0]; 
	int left = corner;
	int middle = ids[corner][1]; 
	int up = getCommon(ids, leftUp, middle, left);
	int right = getNext(ids, left, up, middle);
	int rightUp = getCommon(ids, up, right, middle);

	for(int i = 2; i < sqrt(n_ids) / 2; i++) {
		leftUp = up;
		left = middle;
		up = rightUp;
		middle = right;
		right = getNext(ids, left, up, middle);
		rightUp = getCommon(ids, up, right, middle);
	}
	int down = 0;

	for(int i = 1; i < sqrt(n_ids) / 2; i++) {
		down = middle;

		left = leftUp;
		middle = up;
		right = rightUp;

		up = getUp(ids, left, down, right, middle);
		leftUp = getCommon(ids, up, left, middle);
		rightUp = getCommon(ids, up, right, middle);
	}
	printf("Middle: %d\n", middle);

	for(int i = 0; i <= n_ids; i++) {
		free(ids[i]);
	}
	free(ids);
	free(input);
	return 0;
}


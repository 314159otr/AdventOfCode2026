#include <stdio.h>
#include <stdlib.h>
#include "../shared.h"

// [A]
int append(int value, int n) {
	if (value == 0) {
		return n;
	}
	return value * 10 + n;
}

// [*A]
int multiply(int value, int n) {
	return value * n;
}

// [/A]
int divide(int value, int n) {
	return value / n;
}

// [A->B]
int replaceBy(int value, int old, int new) {
	int result = 0;
	int factor = 1;
	do {
		int digit = value % 10;
		value /= 10;
		if (digit == old) {
			digit = new;
		}
		result = (digit * factor) + result;
		factor *= 10;
	} while (value > 0);

	return result;
}

// [oct]
int oct(int value) {
	int result = 0;
	int factor = 1;
	while(value > 0) {
		int remainder = value % 8;
		value /= 8;
		result = (remainder * factor) + result;
		factor *= 10;
	}
	return result;
}

// [bksp]
int bksp(int value) {
	return value / 10;
}

int press(int value, char* button) {
	switch(button[1]) {
		case '*':
			return multiply(value, button[2] - '0');
		case '/':
			return divide(value, button[2] - '0');
		case 'o':
			return oct(value);
		case 'b':
			return bksp(value);
		default:
			if(button[2] == ']') {
				return append(value, button[1] - '0');
			} else {
				return replaceBy(value, button[1] - '0', button[4] - '0');
			}
	}
	return -1;
}

void store(int* results, int value) {
	int i = 0;
	for(; results[i] != -1; i++) {
		if (results[i] == value) {
			return;
		}
	}
	results[i] = value;
	return;
}

void calculate(int value, char** buttons, int buttons_len, int* results, int times) {
	if (times >= 3) {return;}
	for(int i = 0; i < buttons_len; i++) {
		int x = press(value, buttons[i]);
		store(results, x);
		calculate(x, buttons, buttons_len, results, times + 1);
	}
	return;
}

int main() {
	size_t file_len = 0;
	char* input = read_file("input.txt", &file_len);
	if (!input) {
		return 1;
	}
	int buttons_len = 0;

	for(int i = 0; i < (int)file_len; i++) {
		if (input[i] == '[') {
			buttons_len++;
		}
	}

	char** buttons = malloc(sizeof(char*) * buttons_len);
	if (!buttons) {
		return 1;
	}
	int* results = malloc(sizeof(int) * buttons_len * buttons_len * buttons_len);
	if (!results) {
		return 1;
	}
	for(int i = 0; i < (buttons_len * buttons_len * buttons_len); i++) {
		results[i] = -1;
	}

	int button_start = 0;
	int buttons_index = 0;
	for(int i = 0; i < (int)file_len; i++) {
		if (input[i] == '[') {
			button_start = i;
		}
		if (input[i] == ']') {
			int len = i - button_start + 1;
			buttons[buttons_index] = malloc((len + 1) * sizeof(char));
			if (!buttons[buttons_index]) {
				return 1;
			}
			int index = 0;
			for(int j = button_start; j <= i; j++) {
				buttons[buttons_index][index] = input[j];
				index++;
			}
			buttons[buttons_index][index] = '\0';
			buttons_index++;
		}
	}

	calculate(0, buttons, buttons_len, results, 0);
	int result = 0;
	for(int i = 0; results[i] != -1; i++) {
		result += results[i];
	}
	printf("%d\n", result);

	for( int i = 0; i < buttons_len; i++) {
		free(buttons[i]);
	}
	free(buttons);
	free(results);
	free(input);
	return 0;
}








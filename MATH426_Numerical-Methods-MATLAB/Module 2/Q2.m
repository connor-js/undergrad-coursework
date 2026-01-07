% QUESTION 2
% Creates all of the matricies that will be used
A = [2 -1 3; -2 0 1];
B = [1 1; -2 2; 4 4];
C = [4 4 0; -2 2 -1; 3 3 -1];
D = [0 1 1; 2 4 5; -1 4 4];

a = [1; -1; 2];
b = [-1; -1; 0];

% Question 2a
A*B

% Question 2b
C.*D
C*D

% Question 2c
a.*b

% Question 2d
dp1 = sum(a .* b)
dp2 = a' * b



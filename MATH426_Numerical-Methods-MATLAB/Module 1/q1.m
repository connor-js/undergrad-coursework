% QUESTION 1
% Question 1 (a)

A = [1,2,1;3,1,2;2,2,3];
b = [2;8;9];
answer = A\b

% Question 1 (setup for b + c)

A = [17,24,1,8,15;23,5,7,14,16;4,6,13,20,22;10,12,19,21,3;11,18,25,2,9];
b1 = [2;2;3;4;1];
b2 = [4;-1;4;-1;-1];
b3 = [4;3;-2;-2;4];


% Question 1 (b)
answer = A\b1
answer = A\b2
answer = A\b3


% Question 1 (c)
bList = [b1, b2, b3];
answer = A \ bList


% QUESTION 2
% Question 2 (a)
A = [1,-1,1;0,2,2;1,3,-1]
[P,D] = eig(A);
check = P * D * inv(P)

% Question 2 (b)
B = [1,2,1;1,-1,2;-2,-7,-1];
BEval = eig(B)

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









% QUESTION 2
% Question 2 (a)
A = [1,-1,1;0,2,2;1,3,-1]
[P,D] = eig(A);
check = P * D * inv(P)

% Question 2 (b)
B = [1,2,1;1,-1,2;-2,-7,-1];
BEval = eig(B)







% QUESTION 3
% Question 3 (a1)
x = -2*pi : 0.01 : 2*pi;
y = 2*sin(x) + cos(x);
plot(x,y);
grid on;
xlabel('x');
ylabel('y');
title('Plot of y = 2sin(x) + cos(x)');

% Question 3 (a2)
x = 0 : 0.01 : 2*pi;
y = exp(x) .* cos(x);
plot(x,y);
grid on;
xlabel('x');
ylabel('y');
title('Plot of y = e^x * cos(x)');

% Question 3 (a3)
x = -5 : 0.01 : 5;
y = 1 ./ (1+x.^2);
plot(x,y);
grid on;
xlabel('x');
ylabel('y');
title('Plot of y = 1 / (1+x^2)');

% Question 3 (b)
x = -pi/2 : 0.01 : pi/2;
y = 1 ./ ((cos(x)).^2 + (2^2 * sin(x)).^2);
plot(x,y);

hold on;
y = 1 ./ ((cos(x)).^2 + (3^2 * sin(x)).^2);
plot(x,y);

y = 1 ./ ((cos(x)).^2 + (4^2 * sin(x)).^2);
plot(x,y);
hold off;

grid on;
xlabel('x');
ylabel('y');
title('Plot of y = 1 / (1+x^2)');

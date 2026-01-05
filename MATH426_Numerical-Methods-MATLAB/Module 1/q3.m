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

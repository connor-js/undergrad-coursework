% Q1 PART A: Script to evaluate and plot piecewise function
% Uses logical subscripting on interval [0, 4]

% Creates evaluation points
x = linspace(0, 4, 1000);
y = f_1a(x);

% Generates plot of piecewise function
figure;
plot(x, y, 'LineWidth', 2);
grid on;
xlabel('x');
ylabel('f(x)');
title('Piecewise Function: f(x)');

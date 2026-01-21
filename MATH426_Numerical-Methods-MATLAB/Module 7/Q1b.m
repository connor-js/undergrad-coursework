% Q1 PART B: Script to evaluate and plot piecewise function of two variables
% Uses logical subscripting on [0,2] x [0,2]

% Creates mesh grid for evaluation
[X, Y] = meshgrid(linspace(0, 2, 100), linspace(0, 2, 100));
Z = f_1b(X, Y);

% Generates 3D mesh plot of piecewise function
figure;
mesh(X, Y, Z);
xlabel('x');
ylabel('y');
zlabel('f(x,y)');
title('Piecewise Function: f(x,y)');
colorbar;

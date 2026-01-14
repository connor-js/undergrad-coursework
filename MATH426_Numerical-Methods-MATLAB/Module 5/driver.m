% Sets necessary paremeters/variables
format long      % Makes sure double-precision digits are displayed
tolerance = 1e-6;
max_tries = 50;

% Defines the functions
f1 = @(x) cos(x/2) + sin(2*x);
f2 = @(x) x.^6 - x - 1;

% Solves for first function
disp('Result for f(x) = cos(x/2) + sin(2x) ---');
x0_1 = 2; % Initial guess
[root1, iter1] = newton(f1, x0_1, tolerance, max_tries);
fprintf('Root found: %.15f\n', root1);
fprintf('Iterations: %d\n\n', iter1);

% Solves for second function
disp('Result for g(x) = x^6 - x - 1 ---');
x0_2 = 1.5; % Initial guess
[root2, iter2] = newton(f2, x0_2, tolerance, max_tries);
fprintf('Root found: %.15f\n', root2);
fprintf('Iterations: %d\n', iter2);
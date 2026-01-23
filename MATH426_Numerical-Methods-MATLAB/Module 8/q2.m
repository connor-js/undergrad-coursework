% Defines objective function using @(x) notation 
% (1) through (4) represent x1, x2, x3, and x4
f = @(x) (x(1) + 10*x(2))^2 + 5*(x(3) - x(4))^2 + ...
         (x(2) - 2*x(3))^4 + 10*(x(1) - x(4))^4;

% Define the initial guess as column vector
x0 = [3; -1; 0; 1];

% 3. Uses fminsearch to find the minimizer and function value
% Includes the 'output' argument for each iterations so can find number
% % it took to complete.
[x, fval, exitflag, output] = fminsearch(f, x0);

% Outputs the results
disp('Minimizer:'); disp(x);
disp('Objective function value:'); disp(fval);
disp('Number of iterations:'); disp(output.iterations);
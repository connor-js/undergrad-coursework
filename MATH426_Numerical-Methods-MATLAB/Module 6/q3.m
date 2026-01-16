% 1. Setup Parameters [cite: 35]
A = [7 4; 4 13];
b = [26; 47];
x0 = [-2; 1];
tol = 1.0e-2;
itmax = 50;

% 2. Run Revised Steepest Descent
% We call the local function defined at the bottom of this file.
% Note: Inputs are reordered to match HW instructions: (x0, A, b, tol, itmax) [cite: 39]
[x, F, it, XVals] = steep(x0, A, b, tol, itmax);

% 3. Prepare Grid for Contour Plot [cite: 12]
% Create a grid slightly larger than the data range
rx = -3:0.1:4; 
ry = 0:0.1:5;
[X, Y] = meshgrid(rx, ry);

% 4. Compute Z Data (Function Evaluation)
% f(x) = 0.5*x'Ax - b'x. We write this component-wise for the grid.
% Note: A(1,2) and A(2,1) are combined (4+4=8) for the XY term.
Z = 0.5*(7*X.^2 + 8*X.*Y + 13*Y.^2) - (26*X + 47*Y);

% 5. Define Custom Contour Levels (The 4th Input 'v') [cite: 46, 188]
% The minimum F is around -83.5. 
% To fill the "blank area" in the center[cite: 48], we specify levels 
% that are packed closely near the minimum (e.g., from -85 to -60).
v = [-96.4, -95, -93, -96:6:30];

% 6. Plotting
figure;
hold on;

% Use the 4-input contour command: contour(X, Y, Z, v) [cite: 189]
[C, H] = contour(X, Y, Z, v); 
clabel(C, H); % Label the lines [cite: 190]

% Plot the path of iterates (XVals) on top [cite: 42]
plot(XVals(:,1), XVals(:,2), 'r-o', 'LineWidth', 2);

% Annotations
title('Steepest Descent with Custom Contours');
xlabel('x_1'); 
ylabel('x_2');
grid on;
hold off;

% Display final results in Command Window
disp('Final x:'); disp(x);
disp('Iterations:'); disp(it);


% --- LOCAL FUNCTIONS ---

function [x, F, it, XVals] = steep(x0, A, b, tol, itmax)
% Revised function header to include XVals [cite: 39]

    x = x0;
    it = 0;
    
    % Initialize XVals with the starting point (stored as a row) [cite: 37]
    XVals = x'; 

    r = b - A*x;
    nr = norm(r);

    while (nr > tol) && (it < itmax)
        Ar = A*r;
        alpha = (r'*r) / (r'*Ar);
        x = x + alpha*r;
        
        % Append new iterate to XVals
        XVals = [XVals; x']; 
        
        r = b - A*x;
        nr = norm(r);
        it = it + 1;
    end

    F = 0.5*(x'*A*x) - (b'*x);
end
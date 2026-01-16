% 1. Define the domain [-2, 2] for both x and y
x = -2:0.1:2; 
y = -2:0.1:2;

% 2. Create the grid for 3D plotting
[X, Y] = meshgrid(x, y);

% 3. Calculate the function f(x,y) = x^2 - y^2
% Note: Use .^ for element-wise exponentiation
Z = X.^2 - Y.^2;

% 4. Create the figure
figure('Name', '3D Plots of f(x,y) = x^2 - y^2');

% Subplot 1: mesh
subplot(2, 2, 1);
mesh(X, Y, Z);
title('Mesh Plot');
xlabel('x'); ylabel('y'); zlabel('f(x,y)');

% Subplot 2: surf
subplot(2, 2, 2);
surf(X, Y, Z);
title('Surf Plot');
xlabel('x'); ylabel('y'); zlabel('f(x,y)');

% Subplot 3: contour
subplot(2, 2, 3);
contour(X, Y, Z);
title('Contour Plot');
xlabel('x'); ylabel('y');

% Subplot 4: surfc
subplot(2, 2, 4);
surfc(X, Y, Z);
title('Surfc (Surface + Contour) Plot');
xlabel('x'); ylabel('y'); zlabel('f(x,y)');
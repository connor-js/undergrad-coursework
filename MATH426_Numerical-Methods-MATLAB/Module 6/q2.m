% Defines domain for u and v
uDomainValues = 0 : 2*pi/64 : 2*pi;
vDomainValues = -2 : 4/64 : 2;

% Creates grid matrices
[uParameterMatrix, vParameterMatrix] = meshgrid(uDomainValues, vDomainValues);

% Calculates x, y and z for parametric surface
xCoordinates = cos(uParameterMatrix) .* cos(vParameterMatrix);
yCoordinates = sin(uParameterMatrix) .* sin(vParameterMatrix);
zCoordinates = sin(vParameterMatrix);

% Plots first graph trying flat shading and HSV colormap
figure(1);
surf(xCoordinates, yCoordinates, zCoordinates);
shading flat
colormap(hsv);
title('Parametric Surface with flat Shading and HSV Colormap');
xlabel('x');
ylabel('y');
zlabel('z');

% Plots second graph trying interpolated shading, jet colormap and camlight
figure(2);
surf(xCoordinates, yCoordinates, zCoordinates);
shading interp;
colormap(jet);
camlight;
title('Parametric Surface with Interprelated Shading, Jet Colormap and Camlight');
xlabel('x');
ylabel('y');
zlabel('z');

% Plot third graph trying rotated view, flat shading and prism colormap
figure(3);
surf(xCoordinates, yCoordinates, zCoordinates);
shading flat;
colormap(prism);
view(-47, 28);
title('Rotated Parametric Surface with Prism Colormap and flat shading');
xlabel('x');
ylabel('y');
zlabel('z');



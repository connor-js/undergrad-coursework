% Q3 PART A: Sparse Poisson solver
% Solves Ax = b where A is sparse Poisson matrix from 5-point stencil

function x = sparsePoissonSolve(b, n)
    % Creates sparse Poisson matrix using gallery command
    % Dimensions: n^2 x n^2 matrix from discretizing Poisson equation
    A = gallery('poisson', n);
    
    % Solves sparse linear system Ax = b
    x = A \ b;
end

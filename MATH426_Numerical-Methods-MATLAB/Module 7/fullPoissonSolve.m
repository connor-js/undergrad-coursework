% Q3 PART B: Full storage Poisson solver
% Solves Bx = b where B is full storage version of Poisson matrix

function x = fullPoissonSolve(b, n)
    % Creates sparse Poisson matrix then converts to full storage
    A = gallery('poisson', n);
    B = full(A);
    
    % Solves full linear system Bx = b
    x = B \ b;
end

% Creates the testing variables
test_inputs = [-5,0,2,4,8,10];

% Runs for loop for each testing variable
for i = test_inputs
    % Displays whats being tested
    disp("-------------------------")
    disp("Input Value:")
    disp(i)

    % Displays test result
    disp("Created Function Result:")
    disp(fact(i))

    % Displays the correct answer
    disp("Correct Result")
    disp(factorial(i))
end



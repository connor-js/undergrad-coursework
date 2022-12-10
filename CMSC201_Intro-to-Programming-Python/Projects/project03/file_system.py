"""
File: filesystem.py
Author: Connor Silbiger
Date: 6/12/22
Lab Section: 56
Description:  This is a program that provides the base for a
functioning file system.
"""


def path_converter(users_path, input_command):
    """
    Function takes in users path and input and makes them workable for other
    functions.
    :param users_path: the path showing users current directory.
    :param input_command: input from the user that determines path.
    :return users_path: edited path that can now be used for other functions.
    """

    # Users path returned as empty directory if "/" specified.
    if input_command[1] == "/":
        users_path = "/"

    # For relative path users path combined without "/" if empty directory.
    elif "/" not in input_command[1] and users_path == "/":
        users_path = users_path + input_command[1]

    # For relative users path combined with "/" if directory not empty.
    elif "/" not in input_command[1]:
        users_path = users_path + "/" + input_command[1]

    # For relative with multiple directories users path combined
    # without "/" if directory is empty.
    elif "/" in input_command[1] and users_path == "/" and \
                                input_command[1][0] != "/":
        users_path = users_path + input_command[1]

    # For relative with multiple directories users path combined.
    # with "/" if directory not empty.
    elif "/" in input_command[1] and input_command[1][0] != "/":
        users_path = users_path + "/" + input_command[1]

    # For absolute path is it returned as is.
    else:
        users_path = input_command[1]

    # Workable data is returned.
    return users_path


def enter_directory(users_path, directory):
    """
    Function locates and defines directory from users path.
    :param users_path: the path showing users current directory.
    :param directory: the existing directory.
    :return: finished recursive loop that is directory being entered
    """
    # Path is converted to list as prepearations for entering directory
    sorted_path = users_path.split("/")

    # Base call that runs when there is no longer directory to move in
    # to from users path.
    if directory.get(sorted_path[0]) == None:
        return directory

    else:
        # Directory from first line of user path is defined
        directory = directory.get(sorted_path[0])

        # First line of users path is removed
        sorted_path = sorted_path[1::]
        sorted_path = "/".join(sorted_path)

        # Recursive call that enters next directory using entered
        # directory and reduced user path.
        return enter_directory(sorted_path, directory)


def locate(file_name, directory, users_path, item_exists):
    """
    Function locates path for specified item or displays item doesen't.
    exist
    :param file_name: the file being searched for.
    :param directory: the existing directory.
    :param users_path: the path showing users current directory.
    :param item_exists: boolean that signals if item exist
    :return item_exists: boolean that has deterimined if exists.
    """
    # For loop that run for each item in directory.
    for key, item in directory.items():

        # Checks if item is a directory or file.
        if "." not in key:
            # Recursive call that enters next directory with path
            # using keys of entered directory.
            new_path = users_path + key + "/"
            item_exists = locate(file_name, item, new_path, item_exists)

        else:
            # Prints path if path leads to file being looked for
            # and returns True to signal value exists.
            if key == file_name:
                print(users_path + key)
                return True

    # Value returned that signals if item was found at least once.
    return item_exists


def check_exist(users_path, directory):
    """
    Function checks if directory and path to it exists.
    :param users_path: the path showing users current directory.
    :param directory: the existing directory.
    :return boolean: true or false depending on if directory exists.
    """
    # Nessacary variables are defined.
    sorted_directory = users_path.split("/")
    count = 0

    # Returns to orignal directory is user has specified.
    if users_path == "/":
        return users_path

    # For loop runs for each directory in path.
    for i in range(len(sorted_directory) - 1):
        # "f" defined to remove from end of path.
        f = len(sorted_directory) - i

        # Removes nothing from path if "f" == 0".
        if f == 0:
            new_path = "/".join(sorted_directory)

        # Removes values as per "f"
        else:
            new_path = "/".join(sorted_directory[:f-1])

        # Empty directory converted to "/" as currently is ""
        # which will break code.
        if new_path == "":
            new_path = "/"

        # If key is with directory, confirmed it exists so
        # path exist and count is added.
        if sorted_directory[f-1] in enter_directory(new_path[1::], \
                                                    directory).keys():
            count += 1

    # Confirms path exists if count equal to length as this means
    # key exists in each directory so true is returned.
    if count == len(sorted_directory) - 1:
        return True

    # False returned if count not equal as means path does not exist.
    return False


def ls(input_command, users_path, directory):
    """
    Function prints a list of items that are within a directory.
    :param input_command: command typed in by the user.
    :param users_path: the path showing users current directory.
    :param directory: the existing directory.
    :return DNE: (function just prints items in directory.)
    """
    # If length is equal to 1 then list of current directort is printed.
    if len(input_command) == 1:
        # Path is converted to list as prepearations for entering directory.
        directory = enter_directory(users_path[1::], directory)

        # Each item in directory is printed.
        for item in directory:
            print(item)

    # Directory is entered and then list of items is taken.
    else:
        # Path is made workable.
        # Checked if path exists
        users_path = path_converter(users_path, input_command)
        path_exist = check_exist(users_path, directory)

        # Directory not entered if file is input.
        if "." in input_command[1]:
            print("error, expected directories, reiceved '.' or file")

        # Directory not entered if path doesen't exist.
        elif path_exist != True:
            print("error, directory does not exist")

        # Directory is entered.
        else:
            # Path converted to list as prepearations for entering directory.
            directory = enter_directory(users_path[1::], directory)

            # Each item in directory is printed.
            for item in directory:
                print(item)


def pwd(user_path):
    """
    Function prints the users path.
    :param user_path: the path of accessing directory.
    :return none: (just prints)
    """
    # Item printed as is because in base directory.
    if user_path == "/":
        print(user_path)

    # "/" addded to end of item for printing.
    else:
        print(user_path + "/")


def rm(file_name, users_path, directory):
    """
    Function removes a file for director but cannot remove directory.
    :param file_name: the file being removed.
    :param users_path: the path showing users current directory.
    :param directory: the existing directory.
    :return none: only removes item using a shallow copy.
    """
    # Directory 'entered' with shallow copy.
    directory = enter_directory(users_path[1::], directory)

    # File not removed because it has no file type "."
    # meaning it is a directory.
    if "." not in file_name:
        print("error, cannot delete directories")

    # File not removed because it is not within the dictionary.
    elif file_name not in directory:
        print("error, file not in directory")

    # File is removed.
    else:
        directory.pop(file_name)


def mkdir(directory_name, users_path, directory):
    """
    Function creates a directory as per users path.
    :param directory_name: the directory being created.
    :param users_path: the path showing users current directory.
    :param directory: the existing directory.
    :return none: only adds to directory using a shallow copy
    """
    # Directory not created if is has illegal symbols.
    if "/" in directory_name or "." in directory_name:
        print("error, must follow naming rules")

    # Directory not created if already exists within directory.
    elif directory_name in enter_directory(users_path[1::], directory):
        print("error, directory already exist.")

    # New directory added to current directory.
    else:
        directory = enter_directory(users_path[1::], directory)
        directory[directory_name] = dict()


def touch(file_name, users_path, directory):
    """
    Function creates a file as per users path.
    :param file_name: the file being created.
    :param users_path: the path showing users current directory.
    :param directory: the existing directory.
    :return none: only adds to directory using a shallow copy
    """

    # Directory not created if is has illegal symbols or doesen't include ".".
    if "/" in file_name or "." not in file_name:
        print("error, must follow naming rules")

    # File not created if already exists within directory.
    elif file_name in enter_directory(users_path[1::], directory):
        print("error, directory already exist")

    # New file added to current directory.
    else:
        directory = enter_directory(users_path[1::], directory)
        directory[file_name] = file_name


def cd(input_command, users_path, directory):
    """
    Function prints a list of items that are within a directory.
    :param input_command: command typed in by the user.
    :param users_path: the path showing users current directory.
    :param directory: the existing directory.
    :return DNE: (function just prints items in directory.)
    """
    # If "/" entered alone taken to original directory
    if input_command[1] == "/":
        users_path = "/"

    # Runs if there are two arguments.
    else:
        # Nessecary variables defined.
        # Path made workable and path checked to see if exists.
        unchanged_path = users_path
        users_path = path_converter(users_path, input_command)
        path_exist = check_exist(users_path, directory)

        # Stops if user trys to list a file.
        if "." in input_command[1]:
            print("error, expected directories, reiceved '.' or file")

        else:
            # If path doesen't exist reverted back to original path.
            if path_exist != True:
                users_path = unchanged_path
                print("error, directory does not exist")

    # Return functioning path.
    return users_path


def main():
    """
    Function runs the file system and its commands.
    :param none: (just main function)
    :return none: (same reasoning above)
    """
    # Necessary variable are defined.
    COMMANDS = ["locate", "cd", "ls", "pwd", "rm", "mkdir", "touch", "exit"]
    current_path = "/"
    run_program = True
    user_directory = {}

    # Program runs as per boolean.
    while run_program == True:
        # Input is taken and split to make useable.
        user_input = input("")
        user_input = user_input.split(" ")

        # Loop stopped if command is not entered.
        if user_input[0] not in COMMANDS:
            print("error, command does not exist")

        # Program finished
        elif user_input[0] == "exit":
            run_program = False

        # Loop stopped if too many arguments given.
        elif len(user_input) > 2:
            print("error, expected two arguments recieved more.")

        # Loop stopped if too little arguments given.
        elif len(user_input) < 2 and user_input[0] != "pwd" and \
                                            user_input[0] != "ls":
            print("error expected two arguments recieved less.")

        # File removed process started.
        elif user_input[0] == "rm":
            rm(user_input[1], current_path, user_directory)

        # Directory create process started.
        elif user_input[0] == "mkdir":
            mkdir(user_input[1], current_path, user_directory)

        # File create process started.
        elif user_input[0] == "touch":
            touch(user_input[1], current_path, user_directory)

        # Current path printed
        elif user_input[0] == "pwd":
            pwd(current_path)

        # Item directory located or signalled item doesen't exist.
        elif user_input[0] == "locate":
            # Process displayed to user so know whats happening.
            print("\nFile in following paths ***************")

            # Function is run.
            check = locate(user_input[1], user_directory, "/", False)
            if check == False:
                print("file not in directory")

        # List process is begun.
        elif user_input[0] == "ls":
            # Process displayed to user so know whats happening.
            print("\nContents for directory ****************")

            # Function is run.
            ls(user_input, current_path, user_directory)

        # Enter directory process begun.
        elif user_input[0] == "cd":
            current_path = cd(user_input, current_path, user_directory)


if __name__ == '__main__':
    # Main function is run.
    main()

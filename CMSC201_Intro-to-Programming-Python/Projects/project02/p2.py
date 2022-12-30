"""
File: p2.py
Author: Connor Silbiger
Date: 15/7/22
Lab Section: 56
Description:  This program get access to data for student swipe in times,
sorts the data to make it usable and then finds insights.
"""


def connect_to_data_file(filename):
    """
    Function connect to the data file return error if unavailable.
    :param filename: name of file being connected to.
    :return infile: (the opened file)
    """
    # Connects to the data file.
    infile = filename

    # If file exists sets infile to opened file.
    try:
        infile = open(filename, "r")

    #returns error message if file doesen't exist.
    except FileNotFoundError:
        print("file was not found, try again")

    # Returns the connected file.
    return infile


def load_dictionary(opened_file):
    """
    File is read and data sorted to create dictionary.
    :param openedfile: opened file that needs to be read.
    :return dictionary: the sorted data.
    """
    # Data file opened and split into list via new line.
    data = opened_file.read()
    data = data.split("\n")
    dictionary = {}

    # Data seperated into key value and values to be added to list.
    for student in data:
        student = student.split(",")
        dict_key = student[0] + "," + student[1]
        dict_list = student[2: len(student)]
        dict_list = ",".join(dict_list)
        dict_list = dict_list.strip()

        # Data added to key if it already exists in ditionary.
        if dict_key in dictionary:
            dictionary[dict_key] = dictionary[dict_key] + [dict_list]

        # New key created if key isn't already in dictionary.
        else:
            dictionary[dict_key] = [dict_list]

    return dictionary


def load_roster(opened_file):
    """
    Function loads reads and sorts data into a list.
    :param opened_file: connected file that needs to be read and sorted.
    :return data: (the list of students)
    """
    # Data file opened and split into list via new line.
    data = opened_file.read()
    data = data.split("\n")

    return data


def print_dictionary(dictionary):
    """
    Function that displays a dictionary to the user in readable format.
    :param dictionary: dictionary that holds data for students.
    :return: None (just needs to print)
    """
    # For loop prints every key and what key holds.
    for student in dictionary:
        print(student, dictionary.get(student))


def display_attendance_data_for_student(student, attendance_log):
    """
    Function displays all attendace data for a singular student.
    :param student: name input to find attendance data for.
    :param attendance_log: dictionary that holds data for students.
    :return: None (just needs to print)
    """
    # Attendance printed if key (student) is in dictionary.
    if student in attendance_log:
        print(student, attendance_log.get(student))

    # Error message printed if key (student) is not in dictionary.
    else:
        print("No student of this name in the attendance log.")


def is_present(student, date, attendance_log):
    """
    Function determines if student attended a specifc days class.
    :param student: name input to find attendance data for.
    :param date: date of attendance data being checked
    :param attendance_log: dictionary that holds data for students.
    :return True or False: depends if student attended or not.
    """
    # Data for student is collected from attendance_log.
    student_data = attendance_log.get(student)

    # For loop gets individual logins, splits them then removes spaces.
    for login in student_data:
        login = login.split(",")
        login[1] = login[1].strip()

        # Checks if login contains date returns True if so.
        if login[1] == date:
            return True

    # Returns false as login for specific date was not found.
    return False


def list_all_students_checked_in(date, attendance_log):
    """
    Function creates list of all students who attended a specific day.
    :param date: date of attendance data being checked.
    :param attendance_log: dictionary that holds data for students.
    :return student_list: list of students who attended specific day.
    """
    # Necessary variables defined.
    student_list = []

    # For loop runs through all students.
    for student in attendance_log:

        # For loop gets individual logins, splits them then removes spaces.
        for login in attendance_log[student]:
            login = login.split(",")
            attended_date = login[1].strip()

            # Checks if login contains date appends to list if if so.
            if attended_date == date:
                student_list.append(student)

    # Returns the completed list.
    return student_list


def list_all_students_checked_in_before(date, time, attendance_log):
    """
    Function lists all students who were early for a specific day.
    :param date: date of attendance data being checked.
    :param time: the time input by user useing to check who was before.
    :param attendance_log: dictionary that holds data for students.
    :return student_list: the list of students in class before time specified.
    """
    # Necessary variables defined.
    student_list = []
    start_time = time
    start_time = start_time.split(":")

    # For loop runs through all students.
    for student in attendance_log:

        # For loop gets individual logins, splits them then removes spaces.
        # Loop also gathers and splits time so comparisons can be made.
        for login in attendance_log[student]:
            login = login.split(",")
            attendance_date = login[1].strip()
            attendance_time = login[0].strip()
            attendance_time = attendance_time.split(":")

            # Checks if login contains date continues if so.
            if attendance_date == date:

                # Checks if student logged in before class started.
                # Appends student to list if so.
                if attendance_time[0] < start_time[0]:
                    student_list.append(student)

                elif attendance_time[0] == start_time[0] and \
                    attendance_time[1] < start_time[1]:
                    student_list.append(student)

                elif attendance_time[0] == start_time[0] and \
                    attendance_time[1] == start_time[1] and \
                    attendance_time[2] < start_time[2]:
                    student_list.append(student)

    # Returns the completed list.
    return student_list


def list_students_attendance_count(roster_data, attendance_log, days_attended):
    """
    Function lists student who attended class for an exact amount specificed.
    :param roster_data: list of all students apart of classes.
    :param attendance_log: dictionary that holds data for students.
    :param days_attended: exact number of days checked.
    :return student_list: List of students who attended num. of times specfied.
    """
    # Necessary variables defined.
    student_list = []

    # For loop runs through all students in roster.
    for student in roster_data:

        # Attempt to make days attended the number of logins.
        try:
            number_attended = len(attendance_log[student])

        # Sets number attended to 0 if given KeyError as it means
        # that they haven't attended class so key isn't in dictionary.
        except KeyError:
            number_attended = 0

        # Adds student to list if days attended matches number specified.
        if number_attended == days_attended:
            student_list.append(student)

    # Returns the completed list.
    return student_list


def get_first_student_to_enter(attendance_log, date):
    """
    Function finds the first person to enter class on a specific day.
    :param attendance_log: dictionary that holds data for students.
    :param date: the date of class checking for.
    :return result: string containing earlies students nme.
    """
    # Necessary variables defined.
    earliest_time = "23:59:59"
    earliest_time = earliest_time.split(":")
    earliest_student = None

    # For loop runs through all students.
    for student in attendance_log:

        # For loop gets individual logins, splits them then removes spaces.
        # Loop also gathers and splits time so comparisons can be made
        for login in attendance_data[student]:
            login = login.split(",")
            attendance_date = login[1].strip()
            attendance_time = login[0].strip()
            attendance_time = attendance_time.split(":")

            # Checks if login contains date continues if so.
            if attendance_date == date:

                # Checks if student logged in before earliest.
                # Makes student new earliest time if so.
                if attendance_time[0] < earliest_time[0]:
                    earliest_time = attendance_time
                    earliest_student = student

                elif attendance_time[0] == earliest_time[0] \
                    and attendance_time[1] < earliest_time[1]:
                    earliest_time = attendance_time
                    earliest_student = student

                elif attendance_time[0] == earliest_time[0] \
                    and attendance_time[1] == earliest_time[1] \
                    and attendance_time[2] < earliest_time[2]:
                    earliest_time = attendance_time
                    earliest_student = student

    return earliest_student


def print_list(xlist):
    """
    Function displays list to the user.
    :param xlist: any list passed through that needs to be printed.
    :return: None (just needs to print)
    """
    # For loop prints all of items in a given list.
    for element in xlist:
        print(element)


def print_count(xlist):
    """
    Function displays length to the user.
    :param xlist: any list passed through thats length needs to be displayed.
    :return: None (just needs to print)
    """
    # Length of list found and displayed to the user.
    length = len(xlist)
    print(f"There were {length} records for this query")


if __name__ == '__main__':

    # File containing attendance data is opened and sorted.
    infile = connect_to_data_file("dataAllShow1stAnd2ndClass.txt")
    if(infile):
        print("connected to data file...")
    else:
        print("issue with data file... STOP")
        exit(1)

    attendance_data = load_dictionary(infile)

    # File containing roster data is opened and sorted.
    infile = connect_to_data_file("rosters.txt")
    if(infile):
        print("connected to data file...")
    else:
        print("issue with data file... STOP")
        exit(1)

    student_roster = load_roster(infile)

    # Data for specific students are displayed to the user.
    print("\n********* Looking up Student Attendance Data ***********")
    display_attendance_data_for_student("Morrison, Simon", attendance_data)
    display_attendance_data_for_student("Arsenault, Al", attendance_data)

    # Data for student on specific date is displayed.
    print("\n******* Looking to see if Student was present on date *********")
    print(is_present("Bower, Amy", "11/5/2022", attendance_data))
    print(is_present("Bower, Amy", "11/17/2022", attendance_data))

    # Displays when students first signed in.
    print("\n**** Students present on this date ****")
    result = list_all_students_checked_in("11/5/2022", attendance_data)
    print_list(result)
    print_count(result)

    # Displays students who started for specific time.
    print("\n**** Those present on date & before a time assigned ****")
    result = list_all_students_checked_in_before("11/5/2022", "08:55:04",
    attendance_data)
    print_list(result)
    print_count(result)

    # The good students that showed up both days are displayed.
    print("\n**** Those who attended BOTH classes ****")
    result = list_students_attendance_count(student_roster, attendance_data, 2)
    print_list(result)
    print_count(result)

    # The students that showed up ONE of the days are displayed.
    print("\n**** Those who attended ONE class ****")
    result = list_students_attendance_count(student_roster, attendance_data, 1)
    print_list(result)
    print_count(result)

    # The students that have not shown up are displayed.
    print("\n**** Those who have NOT attended a SINGLE class ****")
    result = list_students_attendance_count(student_roster, attendance_data, 0)
    print_list(result)
    print_count(result)

    # Earliest student for each day is displayed.
    print("\n**** First student to enter on 11/2/2022 ****")
    print(get_first_student_to_enter(attendance_data, "11/2/2022"))

    print("\n**** First student to enter on 11/3/2022 ****")
    print(get_first_student_to_enter(attendance_data, "11/3/2022"))

    print("\n**** First student to enter on 11/4/2022 ****")
    print(get_first_student_to_enter(attendance_data, "11/4/2022"))

    print("\n**** First student to enter on 11/5/2022 ****")
    print(get_first_student_to_enter(attendance_data, "11/5/2022"))

    print("\n** This is the entire Dictionary Data currently stored **")
    print_dictionary(attendance_data)

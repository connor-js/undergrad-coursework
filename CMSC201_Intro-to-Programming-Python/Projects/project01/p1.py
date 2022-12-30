"""
File: p1.py
Author: Connor Silbiger
Date: 9/16/22
Section: 56
Description:
    The program works with data from a school class's logins and logouts to
    find students not in class, all data for specifc students, all times
    checking in, students who are late to class, the first student to enter
    class.
"""

# Debug set to false to avoid complications.
debug = False

# Data needed for program is imported.
from dataEntry import fill_roster
from dataEntry import fill_attendance_data


def list_students_not_in_class(classRoster, attendData):
    """
    Compares swipe log with the given course roster. Place students that
    did not show up for class into a list.
    :param classRoster:
    :param attendData:
    :return: absent_students
    """
    # List is created.
    absent_students = list()

    # Loop to find absent students.
    for student in classRoster:
        attended = False

        # Loop compares student with list of attendees.
        for attendee in attendData:
            # Atendee string edited to allow for accurate comparison.
            attendee = attendee.split(",")
            attendee = attendee[0:2]
            attendee = attendee[0] + "," + attendee[1]

            # Check to see if student is attending.
            if student == attendee:
                attended = True

        # Student added to absent list if there is no match.
        if attended == False:
            absent_students.append(student)

    # Completed list is returned.
    return absent_students


def list_all_times_checking_in_and_out(fname, attendData):
    """
    Looking at the swiping log, this function will list all in and outs for a
    particular Student.
    :param fname:
    :param attendData:
    :return: swiping_log
    """
    # Swiping log list for student is created.
    swiping_log = list()

    # Loop goes through all students.
    for login in attendData:
        original_login = login
        login = login.split(",")
        exist = False

        # Makes sure entered name is checked not other student.
        if fname == login[0] + "," + login[1]:
            for logout in attendData:
                original_logout = logout
                logout = logout.split(",")

                # Checks if sign in and out exist, returns if so.
                if login[0] == logout[0] and login[1] == logout[1] and \
                    login != logout:
                    swiping_log.append(original_login)
                    swiping_log.append(original_logout)
                    return swiping_log

                # Signals there is only a login (user only swiped once).
                exist = True

            # Returns the one card swipe and data.
            if exist == True:
                swiping_log.append(original_login)
                return swiping_log

    # Returns info saying user did not swipe card.
    swiping_log.append(f"{fname}, class not atteneded")
    return swiping_log


def list_all_times_checked_in(attendData):
    """
    This function returns a list of when all student(s) FIRST swipe in.
    :param attendData:
    :return: login_list
    """
    # Loop goes through all students.
    login_list = attendData
    for login in login_list:
        login = login.split(",")

        # Loop uses previous loop to compare items with eachother.
        for logout in login_list:
            unedited_logout = logout
            logout = logout.split(",")

            # Finds and removes signouts from data list.
            if login[0] == logout[0] and login[1] == logout[1] and \
                login != logout:
                login_list.remove(unedited_logout)

    # Completed list is returned.
    return login_list


def list_students_late_to_class(fname, attendData):
    """
    When given a timestamp string and the swipe log, a list of those records
    of students who swiped in late into the class is produced. This function
    returns a list of when all student(s) FIRST swipe in.
    :param attendData:
    :return: late_list
    """

    # Loop goes through all students.
    login_list = list_all_times_checked_in(attendData)

    # Necessary variables are defined.
    late_list = list()

    # Late time turned to int list so comparisons against sign-ins can be made.
    late_time = fname
    late_time = late_time.split(":")
    for i in range(len(late_time)):
        late_time[i] = int(late_time[i])

    # Loop goes through each student and calculates sign in time as int list.
    for student in login_list:
        unedited_student = student
        student = student.split(",")
        swipe_time = student[2]
        swipe_time = swipe_time.split(":")

        # Two times are compared to see if student is late.
        for i in range(len(swipe_time)):
            swipe_time[i] = int(swipe_time[i])

        if swipe_time[0] > late_time[0]:
            late_list.append(unedited_student)

        elif swipe_time[0] == late_time[0] and swipe_time[1] > late_time[1]:
            late_list.append(unedited_student)

        elif swipe_time[0] == late_time[0] and swipe_time[1] == late_time[1] \
            and swipe_time[2] > late_time[2]:
            late_list.append(unedited_student)

    # List of late students is returned.
    return late_list


def get_first_student_to_enter(attendData):
    """
    This function returns the student that swiped in first. Note,
    the order of the data entered into the swipe log as not the earliest
    student to enter.
    :param attendData:
    :return: earliest_student
    """
    # Placeholder earliest time is defined.
    earliest_student = attendData[0]
    earliest_student = earliest_student.split(",")
    earliest_login = earliest_student[2]
    earliest_login = earliest_login.split(":")

    # Loop determines the login time of each student.
    for student in attendData:
        student = student.split(",")
        student_name = student[0:2]
        login_time = student[2]
        login_time = login_time.split(":")

        # Times compared with and earliest time/student replaced if need be.
        if login_time[0] < earliest_login[0]:
            earliest_student = student_name
            earliest_login = login_time

        elif login_time[0] == earliest_login[0] and \
            login_time[1] < earliest_login[1]:
            earliest_student = student_name
            earliest_login = login_time

        elif login_time[0] == earliest_login[0] and \
            login_time[1] == earliest_login[1] and \
            login_time[2] < earliest_login[2]:
            earliest_student = student_name
            earliest_login = login_time

    # Earliest student returned.
    earliest_student = ",".join(earliest_student)
    return earliest_student


def printList(fname):
    """
    Prints the list.
    :param fname:
    """
    # Returned object/s from function is displayed.
    for object in fname:
        print(object)


if __name__ == '__main__':
    # Class roster is loaded.
    classRoster = fill_roster()

    # Data swipes and times are loaded.
    attendData = fill_attendance_data()

    # Absent students are listed.
    print("****** Students missing in class *************")
    printList(list_students_not_in_class(classRoster, attendData))

    # The signin/out times for specific students are displayed.
    print("\n****** List all swipe in and out for a student *******")
    printList(list_all_times_checking_in_and_out("Lupoli, Shawn", attendData))

    print("\n****** List all swipe in and out for a student *******")
    printList(list_all_times_checking_in_and_out("Allgood, Nick", attendData))

    print("\n****** List all swipe in and out for a student *******")
    printList(list_all_times_checking_in_and_out("Arsenault, Al", attendData))

    # Students who signed in and time the signed in are displayed.
    print("\n****** Check in times for all students who attended***")
    printList(list_all_times_checked_in(attendData))

    # Students late to class are displayed.
    print("\n****** Students that arrived late ********************")
    printList(list_students_late_to_class("09:00:00", attendData))

    # First student to enter the class is displayed.
    print("\n******* Get 1st student to enter class ****************")
    print(get_first_student_to_enter(attendData))

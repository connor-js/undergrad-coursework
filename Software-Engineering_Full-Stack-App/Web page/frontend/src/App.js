import React, { useState, useEffect } from 'react';
import axios from 'axios';

function App() {
  const [students, setStudents] = useState([]);
  const [courses, setCourses] = useState([]);
  const [instructors, setInstructors] = useState([]);
  const [enrollments, setEnrollments] = useState([]);
  const [newStudent, setNewStudent] = useState({ name: '', credits: 0 });
  const [newCourse, setNewCourse] = useState({ title: '', instructorId: '' });
  const [newInstructor, setNewInstructor] = useState({ name: '', department: '' });
  const [enrollData, setEnrollData] = useState({ studentId: '', courseId: '', grade: '' });
  const [errors, setErrors] = useState({
    student: false,
    course: false,
    instructor: false,
    enrollment: false
  });
  const [editingId, setEditingId] = useState({
    student: null,
    course: null,
    instructor: null,
    enrollment: null
  });

  const refreshData = () => {
    axios.get('http://127.0.0.1:5000/students').then(res => setStudents(res.data));
    axios.get('http://127.0.0.1:5000/courses').then(res => setCourses(res.data));
    axios.get('http://127.0.0.1:5000/instructors').then(res => setInstructors(res.data));
    axios.get('http://127.0.0.1:5000/enrollments').then(res => setEnrollments(res.data));
  };

  useEffect(() => { refreshData() }, []);

  const validateInput = (type, data) => {
    let isValid = true;
    const newErrors = { ...errors };

    switch(type) {
      case 'students':
        isValid = !!data.name.trim() && data.credits >= 0;
        newErrors.student = !isValid;
        break;
      case 'courses':
        isValid = !!data.title.trim() && !!data.instructorId;
        newErrors.course = !isValid;
        break;
      case 'instructors':
        isValid = !!data.name.trim() && !!data.department.trim();
        newErrors.instructor = !isValid;
        break;
      case 'enrollments':
        isValid = !!data.studentId && !!data.courseId;
        newErrors.enrollment = !isValid;
        break;
    }

    setErrors(newErrors);
    return isValid;
  };

  const handleEdit = (type, item) => {
    switch(type) {
      case 'student':
        setNewStudent({ name: item.name, credits: item.credits });
        setEditingId({ ...editingId, student: item.id });
        break;
      case 'course':
        setNewCourse({ title: item.title, instructorId: item.instructorId || '' });
        setEditingId({ ...editingId, course: item.id });
        break;
      case 'instructor':
        setNewInstructor({ name: item.name, department: item.department });
        setEditingId({ ...editingId, instructor: item.id });
        break;
      case 'enrollment':
        setEnrollData({ 
          studentId: item.studentId, 
          courseId: item.courseId,
          grade: item.grade || ''
        });
        setEditingId({ ...editingId, enrollment: item.id });
        break;
    }
  };

  const handleCancel = (type) => {
    switch(type) {
      case 'student':
        setNewStudent({ name: '', credits: 0 });
        setEditingId({ ...editingId, student: null });
        break;
      case 'course':
        setNewCourse({ title: '', instructorId: '' });
        setEditingId({ ...editingId, course: null });
        break;
      case 'instructor':
        setNewInstructor({ name: '', department: '' });
        setEditingId({ ...editingId, instructor: null });
        break;
      case 'enrollment':
        setEnrollData({ studentId: '', courseId: '', grade: '' });
        setEditingId({ ...editingId, enrollment: null });
        break;
    }
  };

  const handleSubmit = (pluralType, data, reset) => {
    if (!validateInput(pluralType, data)) return;

    if (pluralType === 'enrollments') {
      const singularType = pluralType.replace(/s$/, '');
      const isEditing = editingId[singularType];
      const id = editingId[singularType];
      
      const existingEnrollment = enrollments.find(e => 
        e.studentId == data.studentId && 
        e.courseId == data.courseId &&
        (!isEditing || e.id != id)
      );

      if (existingEnrollment) {
        setErrors(prev => ({ ...prev, enrollment: true }));
        return;
      }
    }

    const singularType = pluralType.replace(/s$/, '');
    const isEditing = editingId[singularType];
    const url = isEditing 
      ? `http://127.0.0.1:5000/${pluralType}/${editingId[singularType]}`
      : `http://127.0.0.1:5000/${pluralType}`;
    const method = isEditing ? 'put' : 'post';

    axios({
      method: method,
      url: url,
      data: data
    }).then(() => {
      reset();
      refreshData();
      handleCancel(singularType);
    });
  };

  const handleDelete = (pluralType, id) => {
    axios.delete(`http://127.0.0.1:5000/${pluralType}/${id}`)
      .then(refreshData);
  };

  return (
    <div style={{ padding: '20px', maxWidth: '800px', margin: '0 auto' }}>
      {/* Students Section */}
      <div style={{ marginBottom: '2rem', padding: '1rem', border: '1px solid #ccc' }}>
        <h2>Students</h2>
        <input
          value={newStudent.name}
          onChange={e => {
            setNewStudent({...newStudent, name: e.target.value});
            setErrors({...errors, student: false});
          }}
          placeholder="Student name"
          style={{ marginRight: '10px', border: errors.student ? '2px solid red' : '' }}
        />
        <input
          type="number"
          min="0"
          value={newStudent.credits}
          onChange={e => {
            const value = parseInt(e.target.value);
            const credits = isNaN(value) ? 0 : Math.max(0, value);
            setNewStudent({...newStudent, credits});
            setErrors({...errors, student: false});
          }}
          placeholder="Number of credits"
          style={{ marginRight: '10px', border: errors.student ? '2px solid red' : '' }}
        />
        <button onClick={() => handleSubmit('students', newStudent, () => setNewStudent({ name: '', credits: 0 }))}>
          {editingId.student ? 'Update Student' : 'Add Student'}
        </button>
        {editingId.student && (
          <button 
            onClick={() => handleCancel('student')}
            style={{ marginLeft: '10px', backgroundColor: '#ff9900' }}
          >
            Cancel
          </button>
        )}
        {errors.student && (
          <div style={{ color: 'red', marginTop: '5px' }}>
            {newStudent.credits < 0 ? 'Credits cannot be negative!' : 'Name and credits are required!'}
          </div>
        )}
        {students.map(s => (
          <div key={s.id} style={{ margin: '10px 0', padding: '5px', backgroundColor: '#f5f5f5' }}>
            {s.name} - {s.credits} credits
            <button 
              onClick={() => handleEdit('student', s)}
              style={{ marginLeft: '10px', backgroundColor: '#4CAF50', color: 'white' }}
            >
              Edit
            </button>
            <button 
              onClick={() => handleDelete('students', s.id)}
              style={{ marginLeft: '10px', backgroundColor: '#ff4444', color: 'white' }}
            >
              Delete
            </button>
          </div>
        ))}
      </div>

      {/* Courses Section */}
      <div style={{ marginBottom: '2rem', padding: '1rem', border: '1px solid #ccc' }}>
        <h2>Courses</h2>
        <input
          value={newCourse.title}
          onChange={e => {
            setNewCourse({...newCourse, title: e.target.value});
            setErrors({...errors, course: false});
          }}
          placeholder="Course title"
          style={{ marginRight: '10px', border: errors.course ? '2px solid red' : '' }}
        />
        <select
          value={newCourse.instructorId}
          onChange={e => {
            setNewCourse({...newCourse, instructorId: e.target.value});
            setErrors({...errors, course: false});
          }}
          style={{ marginRight: '10px', border: errors.course ? '2px solid red' : '' }}
        >
          <option value="">Select Instructor</option>
          {instructors.map(i => (
            <option key={i.id} value={i.id}>{i.name} ({i.department})</option>
          ))}
        </select>
        <button onClick={() => handleSubmit('courses', newCourse, () => setNewCourse({ title: '', instructorId: '' }))}>
          {editingId.course ? 'Update Course' : 'Add Course'}
        </button>
        {editingId.course && (
          <button 
            onClick={() => handleCancel('course')}
            style={{ marginLeft: '10px', backgroundColor: '#ff9900' }}
          >
            Cancel
          </button>
        )}
        {errors.course && <div style={{ color: 'red', marginTop: '5px' }}>Title and instructor are required!</div>}
        {courses.map(c => (
          <div key={c.id} style={{ margin: '10px 0', padding: '5px', backgroundColor: '#f5f5f5' }}>
            {c.title} - {c.instructor}
            <button 
              onClick={() => handleEdit('course', c)}
              style={{ marginLeft: '10px', backgroundColor: '#4CAF50', color: 'white' }}
            >
              Edit
            </button>
            <button 
              onClick={() => handleDelete('courses', c.id)}
              style={{ marginLeft: '10px', backgroundColor: '#ff4444', color: 'white' }}
            >
              Delete
            </button>
          </div>
        ))}
      </div>

      {/* Instructors Section */}
      <div style={{ marginBottom: '2rem', padding: '1rem', border: '1px solid #ccc' }}>
        <h2>Instructors</h2>
        <input
          value={newInstructor.name}
          onChange={e => {
            setNewInstructor({...newInstructor, name: e.target.value});
            setErrors({...errors, instructor: false});
          }}
          placeholder="Instructor name"
          style={{ marginRight: '10px', border: errors.instructor ? '2px solid red' : '' }}
        />
        <input
          value={newInstructor.department}
          onChange={e => {
            setNewInstructor({...newInstructor, department: e.target.value});
            setErrors({...errors, instructor: false});
          }}
          placeholder="Department"
          style={{ marginRight: '10px', border: errors.instructor ? '2px solid red' : '' }}
        />
        <button onClick={() => handleSubmit('instructors', newInstructor, () => setNewInstructor({ name: '', department: '' }))}>
          {editingId.instructor ? 'Update Instructor' : 'Add Instructor'}
        </button>
        {editingId.instructor && (
          <button 
            onClick={() => handleCancel('instructor')}
            style={{ marginLeft: '10px', backgroundColor: '#ff9900' }}
          >
            Cancel
          </button>
        )}
        {errors.instructor && <div style={{ color: 'red', marginTop: '5px' }}>Name and department are required!</div>}
        {instructors.map(i => (
          <div key={i.id} style={{ margin: '10px 0', padding: '5px', backgroundColor: '#f5f5f5' }}>
            {i.name} - {i.department}
            <button 
              onClick={() => handleEdit('instructor', i)}
              style={{ marginLeft: '10px', backgroundColor: '#4CAF50', color: 'white' }}
            >
              Edit
            </button>
            <button 
              onClick={() => handleDelete('instructors', i.id)}
              style={{ marginLeft: '10px', backgroundColor: '#ff4444', color: 'white' }}
            >
              Delete
            </button>
          </div>
        ))}
      </div>

      {/* Enrollments Section with Grade Management */}
      <div style={{ padding: '1rem', border: '1px solid #ccc' }}>
        <h2>Enrollments</h2>
        <select
          value={enrollData.studentId}
          onChange={e => {
            setEnrollData({...enrollData, studentId: e.target.value});
            setErrors({...errors, enrollment: false});
          }}
          style={{ marginRight: '10px', border: errors.enrollment ? '2px solid red' : '' }}
        >
          <option value="">Select Student</option>
          {students.map(s => (
            <option key={s.id} value={s.id}>{s.name}</option>
          ))}
        </select>
        <select
          value={enrollData.courseId}
          onChange={e => {
            setEnrollData({...enrollData, courseId: e.target.value});
            setErrors({...errors, enrollment: false});
          }}
          style={{ marginRight: '10px', border: errors.enrollment ? '2px solid red' : '' }}
        >
          <option value="">Select Course</option>
          {courses.map(c => (
            <option key={c.id} value={c.id}>{c.title}</option>
          ))}
        </select>
        <select
          value={enrollData.grade}
          onChange={e => setEnrollData({...enrollData, grade: e.target.value})}
          style={{ marginRight: '10px' }}
        >
          <option value="">Select Grade</option>
          {['A', 'B', 'C', 'D', 'F', 'W'].map(grade => (
            <option key={grade} value={grade}>{grade}</option>
          ))}
        </select>
        <button onClick={() => handleSubmit('enrollments', enrollData, () => 
          setEnrollData({ studentId: '', courseId: '', grade: '' }))}
        >
          {editingId.enrollment ? 'Update Enrollment' : 'Enroll'}
        </button>
        {editingId.enrollment && (
          <button 
            onClick={() => handleCancel('enrollment')}
            style={{ marginLeft: '10px', backgroundColor: '#ff9900' }}
          >
            Cancel
          </button>
        )}
        {errors.enrollment && (
          enrollData.studentId && enrollData.courseId ? 
            <div style={{ color: 'red', marginTop: '5px' }}>Student already enrolled in this course!</div> :
            <div style={{ color: 'red', marginTop: '5px' }}>Both student and course must be selected!</div>
        )}
        {enrollments.map(e => (
          <div key={e.id} style={{ margin: '10px 0', padding: '5px', backgroundColor: '#f5f5f5' }}>
            {e.student} → {e.course} ({e.grade || 'No grade'})
            <button 
              onClick={() => handleEdit('enrollment', e)}
              style={{ marginLeft: '10px', backgroundColor: '#4CAF50', color: 'white' }}
            >
              Edit
            </button>
            <button 
              onClick={() => handleDelete('enrollments', e.id)}
              style={{ marginLeft: '10px', backgroundColor: '#ff4444', color: 'white' }}
            >
              Drop
            </button>
          </div>
        ))}
      </div>
    </div>
  );
}

export default App;
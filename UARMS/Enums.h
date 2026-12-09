#pragma once
// Enumerations shared by the whole application.

namespace UARMS {

	public enum class UserRole { STUDENT, LECTURER, FACULTY_INTERN, COUNSELOR, ADMIN };

	public enum class Gender { MALE, FEMALE, OTHER };

	public enum class StudentStatus { ACTIVE, SUSPENDED, WITHDRAWN, GRADUATED };

	public enum class DegreeClass { FIRST_CLASS, SECOND_CLASS_UPPER, SECOND_CLASS_LOWER, THIRD_CLASS, PASS, FAIL };
}

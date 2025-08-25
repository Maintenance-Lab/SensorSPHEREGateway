function(git_get_submodules)
	if(GIT_EXECUTABLE)
		get_filename_component(WORKING_DIR ${CMAKE_SOURCE_DIR} DIRECTORY)
		message(STATUS "Updating submodules: ${CMAKE_CURRENT_BINARY_DIR}")
		execute_process(
			COMMAND ${GIT_EXECUTABLE} submodule update --init --recursive --remote
			# WORKING_DIRECTORY ${WORKING_DIR}
			# OUTPUT_VARIABLE FOO_VERSION
			# RESULT_VARIABLE ERROR_CODE
			OUTPUT_STRIP_TRAILING_WHITESPACE
		)
		execute_process(
			COMMAND ${GIT_EXECUTABLE} submodule foreach git pull origin master
		)
	endif()
endfunction()

function(git_get_branch branch_name)
	if (GIT_EXECUTABLE)
		execute_process(
			COMMAND ${GIT_EXECUTABLE} branch --show-current
			OUTPUT_VARIABLE GIT_BRANCH
			OUTPUT_STRIP_TRAILING_WHITESPACE
			ERROR_QUIET
		)
	endif()
	set(${branch_name} ${GIT_BRANCH} PARENT_SCOPE)
endfunction()


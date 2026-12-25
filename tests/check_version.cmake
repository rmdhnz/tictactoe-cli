foreach(flag IN ITEMS --version -v)
    execute_process(
        COMMAND "${EXECUTABLE}" "${flag}"
        RESULT_VARIABLE result
        OUTPUT_VARIABLE output
        ERROR_VARIABLE error
        OUTPUT_STRIP_TRAILING_WHITESPACE
        TIMEOUT 5)

    if(NOT "${result}" STREQUAL "0")
        message(FATAL_ERROR "${flag} failed (${result}): ${error}")
    endif()
    if(NOT "${output}" STREQUAL "tictactoe ${EXPECTED_VERSION}")
        message(FATAL_ERROR "${flag} returned unexpected output: '${output}'")
    endif()
    if(NOT "${error}" STREQUAL "")
        message(FATAL_ERROR "${flag} wrote to stderr: '${error}'")
    endif()
endforeach()

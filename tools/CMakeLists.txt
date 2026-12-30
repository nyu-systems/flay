# ##################################################################################################
# Reference File Checker
# ##################################################################################################
set(FLAY_REFERENCE_CHECKER_SOURCES reference_checker.cpp)

add_executable(flay_reference_checker ${FLAY_REFERENCE_CHECKER_SOURCES})
add_dependencies(flay_reference_checker linkflay)
if(ENABLE_TESTING AND ENABLE_TOOLS_TARGET_BMV2 AND ENABLE_BMV2)
  add_dependencies(flay_reference_checker p4c-bm2-ss linkbmv2)
endif()
target_link_libraries(
  flay_reference_checker PRIVATE flay ${FLAY_LIBS} ${P4C_LIBRARIES} ${P4C_LIB_DEPS}
                                 ${CMAKE_THREAD_LIBS_INIT}
)

# ##################################################################################################
# Reference File Checker
# ##################################################################################################
set(FLAY_REFERENCE_CHECKER_SOURCES reference_checker.cpp)

add_executable(flay_reference_checker ${FLAY_REFERENCE_CHECKER_SOURCES})
add_dependencies(flay_reference_checker linkflay)
target_link_libraries(
  flay_reference_checker PRIVATE flay ${FLAY_LIBS} ${P4C_LIBRARIES} ${P4C_LIB_DEPS}
                                 ${CMAKE_THREAD_LIBS_INIT}
)

add_executable(flay_compare compare.cpp)
add_dependencies(flay_compare linkflay)
target_link_libraries(flay_compare PRIVATE flay ${FLAY_LIBS} ${P4C_LIBRARIES} ${P4C_LIB_DEPS})

if(ENABLE_TESTING AND ENABLE_TOOLS_TARGET_BMV2)
  set(cases ${flay_SOURCE_DIR}/targets/bmv2/test/equivalence)
  foreach(case rewrite changed extern table uninitialized)
    add_test(NAME flay-compare/${case}
             COMMAND flay_compare bmv2 v1model Ingress ${cases}/source.p4 ${cases}/${case}.p4)
  endforeach()
  set_tests_properties(flay-compare/rewrite PROPERTIES PASS_REGULAR_EXPRESSION "Equivalent")
  set_tests_properties(flay-compare/changed PROPERTIES PASS_REGULAR_EXPRESSION "Different.*arg2\\.ingress_port = 8")
  set_tests_properties(flay-compare/extern flay-compare/table flay-compare/uninitialized
                       PROPERTIES PASS_REGULAR_EXPRESSION "Inconclusive")
endif()

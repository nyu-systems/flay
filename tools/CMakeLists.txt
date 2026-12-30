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
  function(add_flay_comparison source candidate expected)
    set(cases ${flay_SOURCE_DIR}/targets/bmv2/test/equivalence)
    add_test(NAME flay-compare/${candidate}
             COMMAND flay_compare bmv2 v1model Ingress ${cases}/${source}.p4 ${cases}/${candidate}.p4)
    set_tests_properties(flay-compare/${candidate} PROPERTIES PASS_REGULAR_EXPRESSION "${expected}")
  endfunction()

  add_flay_comparison(source rewrite "Equivalent")
  add_flay_comparison(source changed "Different.*arg2\\.ingress_port = 8")
  add_flay_comparison(source extern "Inconclusive")
  add_flay_comparison(source table "Inconclusive")
  add_flay_comparison(source uninitialized "Inconclusive")
  add_flay_comparison(header header-rewrite "Equivalent")
  add_flay_comparison(header header-changed "Different.*arg0\\.tag\\.\\*valid = true.*arg0\\.tag\\.id = 8")
  add_flay_comparison(header header-invalid-read "Inconclusive")
  add_flay_comparison(header header-invalidate "Inconclusive")
endif()

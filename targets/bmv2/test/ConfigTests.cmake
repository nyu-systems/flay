set (CONFIG_EXTRA_OPTS "--reference-folder ${CMAKE_CURRENT_LIST_DIR}/testdata/config")

p4tools_add_test_with_args(
  P4TEST "${CMAKE_CURRENT_LIST_DIR}/programs/v1model_simple_example.p4"
  TAG "flay-bmv2-v1model-config" ALIAS "v1model_simple_example.p4" DRIVER ${FLAY_REFERENCE_DRIVER}
  TARGET "bmv2" ARCH "v1model" CONTROL_PLANE_UPDATES "${CMAKE_CURRENT_LIST_DIR}/protos/v1model_simple_example/update*.txtpb" TEST_ARGS "${CONFIG_EXTRA_OPTS}"
)

p4tools_add_test_with_args(
  P4TEST "${CMAKE_CURRENT_LIST_DIR}/programs/v1model_dead_ternary_table.p4"
  TAG "flay-bmv2-v1model-config" ALIAS "v1model_dead_ternary_table.p4" DRIVER ${FLAY_REFERENCE_DRIVER}
  TARGET "bmv2" ARCH "v1model" CONTROL_PLANE_UPDATES "${CMAKE_CURRENT_LIST_DIR}/protos/v1model_dead_ternary_table/update*.txtpb" TEST_ARGS "${CONFIG_EXTRA_OPTS}"
)

p4tools_add_test_with_args(
  P4TEST "${P4C_SOURCE_DIR}/testdata/bmv2/v1model/basic_routing.p4"
  TAG "flay-bmv2-v1model-config" ALIAS "basic_routing.p4" DRIVER ${FLAY_REFERENCE_DRIVER}
  TARGET "bmv2" ARCH "v1model" CONTROL_PLANE_UPDATES "${CMAKE_CURRENT_LIST_DIR}/protos/basic_routing/update*.txtpb" TEST_ARGS "${CONFIG_EXTRA_OPTS}"
)

p4tools_add_test_with_args(
  P4TEST "${P4C_SOURCE_DIR}/testdata/bmv2/v1model/pins/pins_middleblock.p4"
  TAG "flay-bmv2-v1model-config" ALIAS "pins_middleblock.p4" DRIVER ${FLAY_REFERENCE_DRIVER}
  TARGET "bmv2" ARCH "v1model" CONTROL_PLANE_UPDATES "${CMAKE_CURRENT_LIST_DIR}/protos/pins_middleblock/update*.txtpb" TEST_ARGS "--user-p4info ${CMAKE_CURRENT_LIST_DIR}/protos/pins_middleblock/p4info.txtpb ${CONFIG_EXTRA_OPTS}"
)

p4tools_add_test_with_args(
  P4TEST "${P4C_SOURCE_DIR}/testdata/bmv2/v1model/dash/dash-pipeline.p4"
  TAG "flay-bmv2-v1model-config" ALIAS "dash-pipeline.p4" DRIVER ${FLAY_REFERENCE_DRIVER}
  TARGET "bmv2" ARCH "v1model" CONTROL_PLANE_UPDATES "${CMAKE_CURRENT_LIST_DIR}/protos/dash-pipeline/update*.txtpb" TEST_ARGS "${CONFIG_EXTRA_OPTS}"
)

p4tools_add_test_with_args(
  P4TEST "${CMAKE_CURRENT_LIST_DIR}/programs/v1model_entries_table.p4"
  TAG "flay-bmv2-v1model-config" ALIAS "v1model_entries_table.p4" DRIVER ${FLAY_REFERENCE_DRIVER}
  TARGET "bmv2" ARCH "v1model" CONTROL_PLANE_UPDATES "${CMAKE_CURRENT_LIST_DIR}/protos/v1model_entries_table/update*.txtpb" TEST_ARGS "${CONFIG_EXTRA_OPTS}"
)

p4tools_add_test_with_args(
  P4TEST "${CMAKE_CURRENT_LIST_DIR}/programs/v1model_default_override.p4"
  TAG "flay-bmv2-v1model-config" ALIAS "v1model_default_override_1.p4" DRIVER ${FLAY_REFERENCE_DRIVER}
  TARGET "bmv2" ARCH "v1model" CONTROL_PLANE_UPDATES "${CMAKE_CURRENT_LIST_DIR}/protos/v1model_default_override/update_1.txtpb" TEST_ARGS "--reference-file ${CMAKE_CURRENT_LIST_DIR}/testdata/config/v1model_default_override_1.ref"
)

p4tools_add_test_with_args(
  P4TEST "${CMAKE_CURRENT_LIST_DIR}/programs/v1model_default_override.p4"
TAG "flay-bmv2-v1model-config" ALIAS "v1model_default_override_2.p4" DRIVER ${FLAY_REFERENCE_DRIVER}
  TARGET "bmv2" ARCH "v1model" CONTROL_PLANE_UPDATES "${CMAKE_CURRENT_LIST_DIR}/protos/v1model_default_override/update_2.txtpb" TEST_ARGS "--reference-file ${CMAKE_CURRENT_LIST_DIR}/testdata/config/v1model_default_override_2.ref"
)

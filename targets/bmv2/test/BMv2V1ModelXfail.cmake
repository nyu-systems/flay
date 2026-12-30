# XFAILS: tests that currently fail. Most of these are temporary.
# ================================================

# Wildcard failing tests for now. TODO:  Classify.
p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "Compiler Bug|Unimplemented compiler support"
  issue4739.p4 # type ForStatement not implemented in the core stepper
  loop-3-clause-tricky2.p4 # type ForStatement not implemented in the core stepper
)

p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "Unsupported assignment"
)

p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "Unknown or unimplemented extern method: .*"
)

# These are custom externs we do not implement.
p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "Unknown or unimplemented extern method: .*"
  generic-extern-instance-argument.p4 # Custom extern function observe.
  issue1882.p4 # Unknown or unimplemented extern method: extr.increment
  issue1882-1.p4 # Unknown or unimplemented extern method: extr.increment
  issue2664.p4 # Unknown or unimplemented extern method: ipv4_checksum.update
  issue1193.p4 # Unknown or unimplemented extern method: c.count
)

p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "Unable to find var .* in the symbolic environment"
  union-valid.p4 # Unable to find var h.u.*valid; in the symbolic environment.
  issue3091.p4 # WONTFIX Unable to find var ternary; in the symbolic environment.
)

p4tools_add_xfail_reason(
  "flay-bmv2-v1model" "Only constants are supported"
  parser-unroll-test10.p4 # Value meta.hs_next_index; is not a constant. Only constants are
                          # supported as part of a state variable.
                          # hdr.hs[meta.hs_next_index].setValid();
)

p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "Unsupported type argument for Value Set"
  pvs-nested-struct.p4
)

p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "Parser state .* was already visited. We currently do not support parser loops."
  issue2314.p4
  invalid-hdr-warnings1.p4
  parser-unroll-test9.p4
  parser-unroll-issue3537.p4
  parser-unroll-issue3537-1.p4
  issue281.p4
  fabric.p4
)

# When trying to remove dead code we can not find a particular node in the reachability map.
# Often this happens because the compiler optimizes the expression away and Flay never sees it.
# TODO: For now, we use a warning, but maybe this should be an error?
p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "error: Unable to find node .* in the reachability map"
  # issue2345-multiple_dependencies.p4
  # issue2345-with_nested_if.p4
  # issue420.p4
  # predication_issue_3.p4
  # dash-pipeline.p4
)

# We are trying to map a duplicate condition to the reachability map.
# This can happen when the source information is ambiguous.
# Unclear how to resolve this issue as it emerges from unclean compiler passes.
p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "Reachability mapping for node .* already exists"
)

# The BMv2 compiler also rejects the original programs. Check its diagnostic after Flay
# has compared the specialization with the reference.
if(ENABLE_BMV2)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "Only registers with bit or int types" issue907.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "unsupported exact key expression" issue1062.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "Parser never reaches accept or reject state" issue692.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "next field read" next-def-use.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "Computations are not supported in update_checksum" issue1765-1.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "Only calls to update_checksum" issue841.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "expected a struct" hashing-non-tuple.p4 issue584-1.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "expected type to be a struct" issue3394.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "multiple of 8 bits" issue3225.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "the type should be a struct of headers, stacks, or unions"
                          parser-unroll-test3.p4 parser-unroll-test4.p4 parser-unroll-test5.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model" "not invoked in ingress" v1model_circular_clone_call.p4)
  p4tools_add_xfail_reason("flay-bmv2-v1model-config" "action parameters must be bit<> or int<>"
                          v1model_default_override_1.p4 v1model_default_override_2.p4)
endif()

# Unsupported architecture, now diagnosed before attempting to interpret its blocks.
p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "only supports a 'V1Switch' main package"
  issue1304.p4
)

# Data-dependent control loops are not implemented by the interpreter.
p4tools_add_xfail_reason(
  "flay-bmv2-v1model"
  "type ForStatement not implemented in the core stepper"
  forloop.p4
)

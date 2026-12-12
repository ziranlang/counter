#include "../ui/components.h"

static zx_value current_props(zx_value context) {
  return u_read(context, "props");
}

static zx_value id(zx_value context, zx_value arguments) {
  (void)arguments;
  return u_get(current_props(context), "id");
}

static zx_value label(zx_value context, zx_value arguments) {
  (void)arguments;
  return u_get(current_props(context), "label");
}

static zx_value value(zx_value context, zx_value arguments) {
  (void)arguments;
  return u_get(context, "value");
}

static zx_value double_count(zx_value context, zx_value arguments) {
  (void)arguments;
  zx_value next = zxv_number(zxv_as_number(u_get(context, "value")) * 2);
  u_set(context, "value", next);
  return zxv_call3(u_get(context, "write"), id(context, zxv_undefined()),
                   zxv_string("count"), next);
}

zx_value zx_counter_view(zx_value props, zx_value read, zx_value write) {
  zx_value initial_props = zxv_call0(props);
  zx_value start = u_get(initial_props, "start");
  if (u_is_undefined(start) || u_is_null(start)) {
    start = zxv_number(2);
  }
  zx_value initial =
      zxv_call3(read, u_get(initial_props, "id"), zxv_string("count"), start);
  zx_value context = zxv_object();
  u_set(context, "props", props);
  u_set(context, "value", initial);
  u_set(context, "write", write);

  zx_value attributes = zxv_object();
  u_set(attributes, "id", zxv_bind(id, context));
  u_set(attributes, "onClick", zxv_bind(double_count, context));
  zx_value children = zxv_array();
  u_push(children, zxv_bind(label, context));
  u_push(children, zxv_string(": "));
  u_push(children, zxv_bind(value, context));
  return u_element(zxv_string("button"), attributes, children);
}

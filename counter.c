#include <ziran_value.h>

static zx_value property(zx_value object, const char *name) {
  return zxv_get(object, zxv_string(name));
}

static zx_value current_props(zx_value context) {
  return zxv_call0(property(context, "props"));
}

static zx_value id(zx_value context, zx_value arguments) {
  (void)arguments;
  return property(current_props(context), "id");
}

static zx_value label(zx_value context, zx_value arguments) {
  (void)arguments;
  return property(current_props(context), "label");
}

static zx_value value(zx_value context, zx_value arguments) {
  (void)arguments;
  return property(context, "value");
}

static zx_value double_count(zx_value context, zx_value arguments) {
  (void)arguments;
  zx_value next = zxv_number(zxv_as_number(property(context, "value")) * 2);
  zxv_set(context, zxv_string("value"), next);
  return zxv_call3(property(context, "write"), id(context, zxv_undefined()),
                   zxv_string("count"), next);
}

zx_value zx_counter_view(zx_value props, zx_value read, zx_value write) {
  zx_value initial_props = zxv_call0(props);
  zx_value start = property(initial_props, "start");
  if (zxv_equal(start, zxv_undefined()) || zxv_equal(start, zxv_null())) {
    start = zxv_number(2);
  }
  zx_value initial =
      zxv_call3(read, property(initial_props, "id"), zxv_string("count"), start);
  zx_value context = zxv_object();
  zxv_set(context, zxv_string("props"), props);
  zxv_set(context, zxv_string("value"), initial);
  zxv_set(context, zxv_string("write"), write);

  zx_value attributes = zxv_object();
  zxv_set(attributes, zxv_string("id"), zxv_bind(id, context));
  zxv_set(attributes, zxv_string("onClick"), zxv_bind(double_count, context));
  zx_value children = zxv_array();
  zxv_set(children, zxv_number(0), zxv_bind(label, context));
  zxv_set(children, zxv_number(1), zxv_string(": "));
  zxv_set(children, zxv_number(2), zxv_bind(value, context));
  zx_value element = zxv_object();
  zxv_set(element, zxv_string("tag"), zxv_string("button"));
  zxv_set(element, zxv_string("props"), attributes);
  zxv_set(element, zxv_string("children"), children);
  return element;
}

#include "zx/ui/builder.h"

enum { PROPS, STATE, WRITE, DOUBLE };

static ZxValue property(ZxRuntime *r, ZxValue object, const char *name) {
  return zx_get(r, object, zx_utf8(r, name));
}

static ZxValue id(ZxRuntime *r, ZxValue self, const ZxValue *args, size_t count) {
  (void)args;
  (void)count;
  return property(r, zx_call(r, self.heap->items[PROPS], NULL, 0), "id");
}

static ZxValue label(ZxRuntime *r, ZxValue self, const ZxValue *args, size_t count) {
  (void)args;
  (void)count;
  return property(r, zx_call(r, self.heap->items[PROPS], NULL, 0), "label");
}

static ZxValue value(ZxRuntime *r, ZxValue self, const ZxValue *args, size_t count) {
  (void)r;
  (void)args;
  (void)count;
  return self.heap->items[0].heap->items[0];
}

static ZxValue double_count(ZxRuntime *r, ZxValue self, const ZxValue *args,
                            size_t count) {
  (void)args;
  (void)count;
  ZxValue *captures = self.heap->items;
  ZxValue *stored = captures[STATE].heap->items;
  stored[0] = zx_call(r, captures[DOUBLE], stored, 1);
  ZxValue input[] = {id(r, self, NULL, 0), zx_utf8(r, "count"), stored[0]};
  return zx_call(r, captures[WRITE], input, 3);
}

static ZxValue view(ZxRuntime *r, ZxValue self, const ZxValue *args, size_t count) {
  (void)self;
  if (count != 3) {
    zx_error("counter.view requires properties and data access functions");
  }
  ZxValue props = zx_call(r, args[0], NULL, 0);
  ZxValue start = property(r, props, "start");
  if (start.type == ZX_VOID || start.type == ZX_NULL) {
    start = zx_number(2);
  }
  ZxValue input[] = {property(r, props, "id"), zx_utf8(r, "count"), start};
  ZxValue initial = zx_call(r, args[1], input, 3);
  ZxValue captures[] = {[PROPS] = args[0],
                        [STATE] = zx_cell(r, initial),
                        [WRITE] = args[2],
                        [DOUBLE] = zx_native(r, zx_utf8(r, "math.twice"))};
  ZxUiProperty attributes[] = {
      {"id", zx_native_closure(r, id, &captures[PROPS], 1)},
      {"onClick", zx_native_closure(r, double_count, captures, 4)}};
  ZxValue children[] = {zx_native_closure(r, label, &captures[PROPS], 1),
                        zx_utf8(r, ": "),
                        zx_native_closure(r, value, &captures[STATE], 1)};
  return zx_ui_element(r, "button", attributes, 2, children, 3);
}

void zx_counter_register(ZxRuntime *r, void *host) {
  (void)host;
  zx_register_native(r, "counter.view", view);
}

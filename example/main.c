#include "pumpkin_api.h"
#include <stdio.h>

pumpkin_metadata_t get_meta(void) {
  static const char *authors[] = {"you"};
  return (pumpkin_metadata_t){.name = "my-c-plugin",
                              .version = "0.1.0",
                              .authors = authors,
                              .authors_count = 1,
                              .description = "A simple C plugin for Pumpkin",
                              .dependencies_count = 0,
                              .permissions_count = 0};
}

plugin_callback_code_t on_load(plugin_own_context_t ctx) {
  (void)ctx;
  printf("C plugin loaded!\n");
  pumpkin_plugin_enchantments_result_void_string_t res = {0};
  res.is_err = false;
  exports_plugin_on_load_return(res);
  return PLUGIN_CALLBACK_CODE_EXIT;
}

REGISTER_PUMPKIN_PLUGIN(((pumpkin_plugin_t){.get_metadata = get_meta,
                                            .on_load = on_load}))

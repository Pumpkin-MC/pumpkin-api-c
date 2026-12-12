#include "pumpkin_api.h"
#include <stdlib.h>

static pumpkin_plugin_t g_plugin = {0};

static void pumpkin_string_list_from_cstrs(plugin_list_string_t *dst,
                                           const char **items, size_t count) {
  if (count == 0 || !items) {
    dst->len = 0;
    dst->ptr = NULL;
    return;
  }
  dst->len = count;
  dst->ptr = (plugin_string_t *)malloc(count * sizeof(plugin_string_t));
  for (size_t i = 0; i < count; ++i) {
    plugin_string_dup(&dst->ptr[i], items[i]);
  }
}

void pumpkin_register_plugin(pumpkin_plugin_t plugin) { g_plugin = plugin; }

// --- Metadata export ---

void exports_pumpkin_plugin_metadata_get_metadata(
    exports_pumpkin_plugin_metadata_plugin_metadata_t *ret) {
  if (g_plugin.get_metadata) {
    pumpkin_metadata_t meta = g_plugin.get_metadata();
    plugin_string_dup(&ret->name, meta.name);
    plugin_string_dup(&ret->version, meta.version);
    pumpkin_string_list_from_cstrs(&ret->authors, meta.authors,
                                   meta.authors_count);
    plugin_string_dup(&ret->description, meta.description);
    pumpkin_string_list_from_cstrs(&ret->dependencies, meta.dependencies,
                                   meta.dependencies_count);
    pumpkin_string_list_from_cstrs(&ret->permissions, meta.permissions,
                                   meta.permissions_count);
  } else {
    plugin_string_dup(&ret->name, "unknown");
    plugin_string_dup(&ret->version, "0.0.0");
    ret->authors.ptr = NULL;
    ret->authors.len = 0;
    plugin_string_dup(&ret->description, "No metadata");
    ret->dependencies.ptr = NULL;
    ret->dependencies.len = 0;
    ret->permissions.ptr = NULL;
    ret->permissions.len = 0;
  }
}

// --- Async WIT exports from `plugin` ---

plugin_callback_code_t
exports_plugin_on_load(plugin_own_context_t context_handle) {
  if (g_plugin.on_load) {
    return g_plugin.on_load(context_handle);
  }
  pumpkin_plugin_enchantments_result_void_string_t res = {0};
  res.is_err = false;
  exports_plugin_on_load_return(res);
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t exports_plugin_on_load_callback(plugin_event_t *event) {
  if (g_plugin.on_load_callback) {
    return g_plugin.on_load_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_on_unload(plugin_own_context_t context_handle) {
  if (g_plugin.on_unload) {
    return g_plugin.on_unload(context_handle);
  }
  pumpkin_plugin_enchantments_result_void_string_t res = {0};
  res.is_err = false;
  exports_plugin_on_unload_return(res);
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_on_unload_callback(plugin_event_t *event) {
  if (g_plugin.on_unload_callback) {
    return g_plugin.on_unload_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_event(uint32_t event_id,
                            plugin_own_server_instance_t server,
                            plugin_borrow_event_t event) {
  if (g_plugin.handle_event) {
    return g_plugin.handle_event(event_id, server, event);
  }
  exports_plugin_handle_event_return();
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_event_callback(plugin_event_t *event) {
  if (g_plugin.handle_event_callback) {
    return g_plugin.handle_event_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t exports_plugin_handle_command(
    uint32_t command_id, plugin_own_command_sender_t sender,
    plugin_own_server_instance_t server, plugin_own_consumed_args_t args) {
  if (g_plugin.handle_command) {
    return g_plugin.handle_command(command_id, sender, server, args);
  }
  plugin_result_s32_command_error_t res = {0};
  res.is_err = true;
  exports_plugin_handle_command_return(res);
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_command_callback(plugin_event_t *event) {
  if (g_plugin.handle_command_callback) {
    return g_plugin.handle_command_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t exports_plugin_handle_command_suggestion(
    uint32_t handler_id, plugin_own_command_sender_t sender,
    plugin_own_server_instance_t server, plugin_suggestion_request_t *request) {
  if (g_plugin.handle_command_suggestion) {
    return g_plugin.handle_command_suggestion(handler_id, sender, server,
                                              request);
  }
  plugin_command_suggestions_t suggestions = {0};
  exports_plugin_handle_command_suggestion_return(suggestions);
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_command_suggestion_callback(plugin_event_t *event) {
  if (g_plugin.handle_command_suggestion_callback) {
    return g_plugin.handle_command_suggestion_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_task(uint32_t handler_id,
                           plugin_own_server_instance_t server) {
  if (g_plugin.handle_task) {
    return g_plugin.handle_task(handler_id, server);
  }
  exports_plugin_handle_task_return();
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_task_callback(plugin_event_t *event) {
  if (g_plugin.handle_task_callback) {
    return g_plugin.handle_task_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ipc_message(plugin_plugin_id_t *sender,
                                  plugin_ipc_message_t *message) {
  if (g_plugin.handle_ipc_message) {
    return g_plugin.handle_ipc_message(sender, message);
  }
  plugin_result_ipc_message_string_t res = {0};
  res.is_err = true;
  plugin_string_dup(&res.val.err, "This plugin cannot recieve messages");
  exports_plugin_handle_ipc_message_return(res);
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ipc_message_callback(plugin_event_t *event) {
  if (g_plugin.handle_ipc_message_callback) {
    return g_plugin.handle_ipc_message_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ai_goal_can_start(uint32_t goal_id,
                                        plugin_own_server_instance_t server,
                                        plugin_own_entity_t entity) {
  if (g_plugin.handle_ai_goal_can_start) {
    return g_plugin.handle_ai_goal_can_start(goal_id, server, entity);
  }
  exports_plugin_handle_ai_goal_can_start_return(false);
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ai_goal_can_start_callback(plugin_event_t *event) {
  if (g_plugin.handle_ai_goal_can_start_callback) {
    return g_plugin.handle_ai_goal_can_start_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t exports_plugin_handle_ai_goal_should_continue(
    uint32_t goal_id, plugin_own_server_instance_t server,
    plugin_own_entity_t entity) {
  if (g_plugin.handle_ai_goal_should_continue) {
    return g_plugin.handle_ai_goal_should_continue(goal_id, server, entity);
  }
  exports_plugin_handle_ai_goal_should_continue_return(false);
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ai_goal_should_continue_callback(plugin_event_t *event) {
  if (g_plugin.handle_ai_goal_should_continue_callback) {
    return g_plugin.handle_ai_goal_should_continue_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ai_goal_start(uint32_t goal_id,
                                    plugin_own_server_instance_t server,
                                    plugin_own_entity_t entity) {
  if (g_plugin.handle_ai_goal_start) {
    return g_plugin.handle_ai_goal_start(goal_id, server, entity);
  }
  exports_plugin_handle_ai_goal_start_return();
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ai_goal_start_callback(plugin_event_t *event) {
  if (g_plugin.handle_ai_goal_start_callback) {
    return g_plugin.handle_ai_goal_start_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ai_goal_tick(uint32_t goal_id,
                                   plugin_own_server_instance_t server,
                                   plugin_own_entity_t entity) {
  if (g_plugin.handle_ai_goal_tick) {
    return g_plugin.handle_ai_goal_tick(goal_id, server, entity);
  }
  exports_plugin_handle_ai_goal_tick_return();
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ai_goal_tick_callback(plugin_event_t *event) {
  if (g_plugin.handle_ai_goal_tick_callback) {
    return g_plugin.handle_ai_goal_tick_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ai_goal_stop(uint32_t goal_id,
                                   plugin_own_server_instance_t server,
                                   plugin_own_entity_t entity) {
  if (g_plugin.handle_ai_goal_stop) {
    return g_plugin.handle_ai_goal_stop(goal_id, server, entity);
  }
  exports_plugin_handle_ai_goal_stop_return();
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_ai_goal_stop_callback(plugin_event_t *event) {
  if (g_plugin.handle_ai_goal_stop_callback) {
    return g_plugin.handle_ai_goal_stop_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_generate_phase(uint32_t generator_id,
                                     plugin_generation_phase_t phase,
                                     plugin_own_chunk_buffer_t chunk) {
  if (g_plugin.handle_generate_phase) {
    return g_plugin.handle_generate_phase(generator_id, phase, chunk);
  }
  exports_plugin_handle_generate_phase_return();
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_plugin_handle_generate_phase_callback(plugin_event_t *event) {
  if (g_plugin.handle_generate_phase_callback) {
    return g_plugin.handle_generate_phase_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

// --- Gametest callbacks exports ---

void exports_pumpkin_plugin_gametest_callbacks_invoke_void(
    exports_pumpkin_plugin_gametest_callbacks_void_callback_id_t *callback) {
  if (g_plugin.gametest_callbacks.invoke_void) {
    g_plugin.gametest_callbacks.invoke_void(callback);
  }
}

void exports_pumpkin_plugin_gametest_callbacks_invoke_test(
    exports_pumpkin_plugin_gametest_callbacks_test_callback_id_t *callback,
    exports_pumpkin_plugin_gametest_callbacks_own_test_t test) {
  if (g_plugin.gametest_callbacks.invoke_test) {
    g_plugin.gametest_callbacks.invoke_test(callback, test);
  }
}

plugin_callback_code_t
exports_pumpkin_plugin_gametest_callbacks_invoke_async_test(
    exports_pumpkin_plugin_gametest_callbacks_async_test_callback_id_t
        *callback,
    exports_pumpkin_plugin_gametest_callbacks_own_test_t test) {
  if (g_plugin.gametest_callbacks.invoke_async_test) {
    return g_plugin.gametest_callbacks.invoke_async_test(callback, test);
  }
  exports_pumpkin_plugin_gametest_callbacks_invoke_async_test_return();
  return PLUGIN_CALLBACK_CODE_EXIT;
}

plugin_callback_code_t
exports_pumpkin_plugin_gametest_callbacks_invoke_async_test_callback(
    plugin_event_t *event) {
  if (g_plugin.gametest_callbacks.invoke_async_test_callback) {
    return g_plugin.gametest_callbacks.invoke_async_test_callback(event);
  }
  return PLUGIN_CALLBACK_CODE_EXIT;
}

bool exports_pumpkin_plugin_gametest_callbacks_invoke_block_predicate(
    exports_pumpkin_plugin_gametest_callbacks_block_predicate_callback_id_t
        *callback,
    exports_pumpkin_plugin_gametest_callbacks_block_permutation_t
        *permutation) {
  if (g_plugin.gametest_callbacks.invoke_block_predicate) {
    return g_plugin.gametest_callbacks.invoke_block_predicate(callback,
                                                              permutation);
  }
  return false;
}

bool exports_pumpkin_plugin_gametest_callbacks_invoke_entity_predicate(
    exports_pumpkin_plugin_gametest_callbacks_entity_predicate_callback_id_t
        *callback,
    exports_pumpkin_plugin_gametest_callbacks_borrow_entity_t entity) {
  if (g_plugin.gametest_callbacks.invoke_entity_predicate) {
    return g_plugin.gametest_callbacks.invoke_entity_predicate(callback,
                                                               entity);
  }
  return false;
}

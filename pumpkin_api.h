#ifndef PUMPKIN_API_H
#define PUMPKIN_API_H

#include "plugin.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  const char *name;
  const char *version;

  const char **authors;
  size_t authors_count;

  const char *description;

  const char **dependencies;
  size_t dependencies_count;

  const char **permissions;
  size_t permissions_count;
} pumpkin_metadata_t;

typedef pumpkin_metadata_t (*pumpkin_get_metadata_t)(void);

typedef plugin_callback_code_t (*pumpkin_on_load_t)(
    plugin_own_context_t context_handle);
typedef plugin_callback_code_t (*pumpkin_on_load_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_on_unload_t)(
    plugin_own_context_t context_handle);
typedef plugin_callback_code_t (*pumpkin_on_unload_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_event_t)(
    uint32_t event_id, plugin_own_server_instance_t server,
    plugin_borrow_event_t event);
typedef plugin_callback_code_t (*pumpkin_handle_event_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_command_t)(
    uint32_t command_id, plugin_own_command_sender_t sender,
    plugin_own_server_instance_t server, plugin_own_consumed_args_t args);
typedef plugin_callback_code_t (*pumpkin_handle_command_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_command_suggestion_t)(
    uint32_t handler_id, plugin_own_command_sender_t sender,
    plugin_own_server_instance_t server, plugin_suggestion_request_t *request);
typedef plugin_callback_code_t (*pumpkin_handle_command_suggestion_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_task_t)(
    uint32_t handler_id, plugin_own_server_instance_t server);
typedef plugin_callback_code_t (*pumpkin_handle_task_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_ipc_message_t)(
    plugin_plugin_id_t *sender, plugin_ipc_message_t *message);
typedef plugin_callback_code_t (*pumpkin_handle_ipc_message_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_ai_goal_can_start_t)(
    uint32_t goal_id, plugin_own_server_instance_t server,
    plugin_own_entity_t entity);
typedef plugin_callback_code_t (*pumpkin_handle_ai_goal_can_start_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_ai_goal_should_continue_t)(
    uint32_t goal_id, plugin_own_server_instance_t server,
    plugin_own_entity_t entity);
typedef plugin_callback_code_t (
    *pumpkin_handle_ai_goal_should_continue_callback_t)(plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_ai_goal_start_t)(
    uint32_t goal_id, plugin_own_server_instance_t server,
    plugin_own_entity_t entity);
typedef plugin_callback_code_t (*pumpkin_handle_ai_goal_start_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_ai_goal_tick_t)(
    uint32_t goal_id, plugin_own_server_instance_t server,
    plugin_own_entity_t entity);
typedef plugin_callback_code_t (*pumpkin_handle_ai_goal_tick_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_ai_goal_stop_t)(
    uint32_t goal_id, plugin_own_server_instance_t server,
    plugin_own_entity_t entity);
typedef plugin_callback_code_t (*pumpkin_handle_ai_goal_stop_callback_t)(
    plugin_event_t *event);

typedef plugin_callback_code_t (*pumpkin_handle_generate_phase_t)(
    uint32_t generator_id, plugin_generation_phase_t phase,
    plugin_own_chunk_buffer_t chunk);
typedef plugin_callback_code_t (*pumpkin_handle_generate_phase_callback_t)(
    plugin_event_t *event);

typedef void (*pumpkin_gametest_invoke_void_t)(
    exports_pumpkin_plugin_gametest_callbacks_void_callback_id_t *callback);
typedef void (*pumpkin_gametest_invoke_test_t)(
    exports_pumpkin_plugin_gametest_callbacks_test_callback_id_t *callback,
    exports_pumpkin_plugin_gametest_callbacks_own_test_t test);
typedef plugin_callback_code_t (*pumpkin_gametest_invoke_async_test_t)(
    exports_pumpkin_plugin_gametest_callbacks_async_test_callback_id_t
        *callback,
    exports_pumpkin_plugin_gametest_callbacks_own_test_t test);
typedef plugin_callback_code_t (*pumpkin_gametest_invoke_async_test_callback_t)(
    plugin_event_t *event);
typedef bool (*pumpkin_gametest_invoke_block_predicate_t)(
    exports_pumpkin_plugin_gametest_callbacks_block_predicate_callback_id_t
        *callback,
    exports_pumpkin_plugin_gametest_callbacks_block_permutation_t *permutation);
typedef bool (*pumpkin_gametest_invoke_entity_predicate_t)(
    exports_pumpkin_plugin_gametest_callbacks_entity_predicate_callback_id_t
        *callback,
    exports_pumpkin_plugin_gametest_callbacks_borrow_entity_t entity);

typedef struct {
  pumpkin_gametest_invoke_void_t invoke_void;
  pumpkin_gametest_invoke_test_t invoke_test;
  pumpkin_gametest_invoke_async_test_t invoke_async_test;
  pumpkin_gametest_invoke_async_test_callback_t invoke_async_test_callback;
  pumpkin_gametest_invoke_block_predicate_t invoke_block_predicate;
  pumpkin_gametest_invoke_entity_predicate_t invoke_entity_predicate;
} pumpkin_gametest_callbacks_t;

typedef struct {
  pumpkin_get_metadata_t get_metadata;

  pumpkin_on_load_t on_load;
  pumpkin_on_load_callback_t on_load_callback;

  pumpkin_on_unload_t on_unload;
  pumpkin_on_unload_callback_t on_unload_callback;

  pumpkin_handle_event_t handle_event;
  pumpkin_handle_event_callback_t handle_event_callback;

  pumpkin_handle_command_t handle_command;
  pumpkin_handle_command_callback_t handle_command_callback;

  pumpkin_handle_command_suggestion_t handle_command_suggestion;
  pumpkin_handle_command_suggestion_callback_t
      handle_command_suggestion_callback;

  pumpkin_handle_task_t handle_task;
  pumpkin_handle_task_callback_t handle_task_callback;

  pumpkin_handle_ipc_message_t handle_ipc_message;
  pumpkin_handle_ipc_message_callback_t handle_ipc_message_callback;

  pumpkin_handle_ai_goal_can_start_t handle_ai_goal_can_start;
  pumpkin_handle_ai_goal_can_start_callback_t handle_ai_goal_can_start_callback;

  pumpkin_handle_ai_goal_should_continue_t handle_ai_goal_should_continue;
  pumpkin_handle_ai_goal_should_continue_callback_t
      handle_ai_goal_should_continue_callback;

  pumpkin_handle_ai_goal_start_t handle_ai_goal_start;
  pumpkin_handle_ai_goal_start_callback_t handle_ai_goal_start_callback;

  pumpkin_handle_ai_goal_tick_t handle_ai_goal_tick;
  pumpkin_handle_ai_goal_tick_callback_t handle_ai_goal_tick_callback;

  pumpkin_handle_ai_goal_stop_t handle_ai_goal_stop;
  pumpkin_handle_ai_goal_stop_callback_t handle_ai_goal_stop_callback;

  pumpkin_handle_generate_phase_t handle_generate_phase;
  pumpkin_handle_generate_phase_callback_t handle_generate_phase_callback;

  pumpkin_gametest_callbacks_t gametest_callbacks;
} pumpkin_plugin_t;

void pumpkin_register_plugin(pumpkin_plugin_t plugin);

#define REGISTER_PUMPKIN_PLUGIN(plugin)                                        \
  void exports_plugin_init_plugin(void) { pumpkin_register_plugin(plugin); }

#ifdef __cplusplus
}
#endif

#endif

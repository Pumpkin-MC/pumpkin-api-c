#include "pumpkin_api.hpp"
#include <utility>

static ::pumpkin::Plugin g_plugin = {};

namespace pumpkin {

void register_plugin(Plugin plugin) { g_plugin = plugin; }

} // namespace pumpkin

static wit::vector<wit::string>
to_wit_strings(std::span<const std::string_view> items) {
  auto vec = wit::vector<wit::string>::allocate(items.size());
  for (size_t i = 0; i < items.size(); ++i) {
    vec.initialize(i, wit::string::from_view(items[i]));
  }
  return vec;
}

// WIT exports

exports::pumpkin::plugin::metadata::PluginMetadata
exports::pumpkin::plugin::metadata::GetMetadata() {
  ::pumpkin::Metadata meta =
      g_plugin.get_metadata ? g_plugin.get_metadata() : ::pumpkin::Metadata{};
  return exports::pumpkin::plugin::metadata::PluginMetadata{
      .name = wit::string::from_view(meta.name),
      .version = wit::string::from_view(meta.version),
      .authors = to_wit_strings(meta.authors),
      .description = wit::string::from_view(meta.description),
      .dependencies = to_wit_strings(meta.dependencies),
      .permissions = to_wit_strings(meta.permissions),
  };
}

wit::Task<std::expected<void, wit::string>>
exports::plugin::OnLoad(::pumpkin::plugin::context::Context &&context) {
  if (g_plugin.on_load) {
    co_return co_await g_plugin.on_load(std::move(context));
  }
  co_return {};
}

wit::Task<std::expected<void, wit::string>>
exports::plugin::OnUnload(::pumpkin::plugin::context::Context &&context) {
  if (g_plugin.on_unload) {
    co_return co_await g_plugin.on_unload(std::move(context));
  }
  co_return {};
}

wit::Task<void> exports::plugin::HandleEvent(
    uint32_t event_id, ::pumpkin::plugin::server::Server &&server,
    std::reference_wrapper<const ::pumpkin::plugin::event::Event> event) {
  auto handler = reinterpret_cast<::pumpkin::EventHandlerFn>(
      static_cast<uintptr_t>(event_id));
  co_await handler(std::move(server), event.get());
  co_return;
}

wit::Task<std::expected<int32_t, ::pumpkin::plugin::command::CommandError>>
exports::plugin::HandleCommand(
    uint32_t command_id, ::pumpkin::plugin::command::CommandSender &&sender,
    ::pumpkin::plugin::server::Server &&server,
    ::pumpkin::plugin::command::ConsumedArgs &&args) {
  auto handler = reinterpret_cast<::pumpkin::CommandHandlerFn>(
      static_cast<uintptr_t>(command_id));
  co_return co_await handler(std::move(sender), std::move(server),
                             std::move(args));
}

wit::Task<::pumpkin::plugin::command::CommandSuggestions>
exports::plugin::HandleCommandSuggestion(
    uint32_t handler_id, ::pumpkin::plugin::command::CommandSender &&sender,
    ::pumpkin::plugin::server::Server &&server,
    ::pumpkin::plugin::command::SuggestionRequest request) {
  auto handler = reinterpret_cast<::pumpkin::CommandSuggestionHandlerFn>(
      static_cast<uintptr_t>(handler_id));
  co_return co_await handler(std::move(sender), std::move(server), request);
}

wit::Task<void>
exports::plugin::HandleTask(uint32_t handler_id,
                            ::pumpkin::plugin::server::Server &&server) {
  auto handler = reinterpret_cast<::pumpkin::TaskHandlerFn>(
      static_cast<uintptr_t>(handler_id));
  co_await handler(std::move(server));
  co_return;
}

wit::Task<std::expected<wit::vector<uint8_t>, wit::string>>
exports::plugin::HandleIpcMessage(wit::string sender,
                                  wit::vector<uint8_t> message) {
  if (g_plugin.handle_ipc_message) {
    co_return co_await g_plugin.handle_ipc_message(sender.get_view(),
                                                   message.get_const_view());
  }
  co_return std::unexpected(
      wit::string::from_view("This plugin cannot receive messages"));
}

wit::Task<bool> exports::plugin::HandleAiGoalCanStart(
    uint32_t goal_id, ::pumpkin::plugin::server::Server &&server,
    ::pumpkin::plugin::world::Entity &&entity) {
  auto *goal =
      reinterpret_cast<::pumpkin::AiGoal *>(static_cast<uintptr_t>(goal_id));
  co_return co_await goal->can_start(std::move(server), std::move(entity));
}

wit::Task<bool> exports::plugin::HandleAiGoalShouldContinue(
    uint32_t goal_id, ::pumpkin::plugin::server::Server &&server,
    ::pumpkin::plugin::world::Entity &&entity) {
  auto *goal =
      reinterpret_cast<::pumpkin::AiGoal *>(static_cast<uintptr_t>(goal_id));
  co_return co_await goal->should_continue(std::move(server),
                                           std::move(entity));
}

wit::Task<void>
exports::plugin::HandleAiGoalStart(uint32_t goal_id,
                                   ::pumpkin::plugin::server::Server &&server,
                                   ::pumpkin::plugin::world::Entity &&entity) {
  auto *goal =
      reinterpret_cast<::pumpkin::AiGoal *>(static_cast<uintptr_t>(goal_id));
  co_await goal->start(std::move(server), std::move(entity));
  co_return;
}

wit::Task<void>
exports::plugin::HandleAiGoalTick(uint32_t goal_id,
                                  ::pumpkin::plugin::server::Server &&server,
                                  ::pumpkin::plugin::world::Entity &&entity) {
  auto *goal =
      reinterpret_cast<::pumpkin::AiGoal *>(static_cast<uintptr_t>(goal_id));
  co_await goal->tick(std::move(server), std::move(entity));
  co_return;
}

wit::Task<void>
exports::plugin::HandleAiGoalStop(uint32_t goal_id,
                                  ::pumpkin::plugin::server::Server &&server,
                                  ::pumpkin::plugin::world::Entity &&entity) {
  auto *goal =
      reinterpret_cast<::pumpkin::AiGoal *>(static_cast<uintptr_t>(goal_id));
  co_await goal->stop(std::move(server), std::move(entity));
  co_return;
}

wit::Task<void> exports::plugin::HandleGeneratePhase(
    uint32_t generator_id, ::pumpkin::plugin::world::GenerationPhase phase,
    ::pumpkin::plugin::world::ChunkBuffer &&chunk) {
  auto handler = reinterpret_cast<::pumpkin::ChunkGeneratorFn>(
      static_cast<uintptr_t>(generator_id));
  co_await handler(phase, std::move(chunk));
  co_return;
}

// Gametest callbacks exports

void exports::pumpkin::plugin::gametest_callbacks::InvokeVoid(
    ::pumpkin::plugin::gametest::VoidCallbackId callback) {
  if (g_plugin.gametest_callbacks.invoke_void) {
    g_plugin.gametest_callbacks.invoke_void(callback);
  }
}

void exports::pumpkin::plugin::gametest_callbacks::InvokeTest(
    ::pumpkin::plugin::gametest::TestCallbackId callback,
    ::pumpkin::plugin::gametest::Test &&test) {
  if (g_plugin.gametest_callbacks.invoke_test) {
    g_plugin.gametest_callbacks.invoke_test(callback, std::move(test));
  }
}

wit::Task<void> exports::pumpkin::plugin::gametest_callbacks::InvokeAsyncTest(
    ::pumpkin::plugin::gametest::AsyncTestCallbackId callback,
    ::pumpkin::plugin::gametest::Test &&test) {
  if (g_plugin.gametest_callbacks.invoke_async_test) {
    co_await g_plugin.gametest_callbacks.invoke_async_test(callback,
                                                           std::move(test));
  }
  co_return;
}

bool exports::pumpkin::plugin::gametest_callbacks::InvokeBlockPredicate(
    ::pumpkin::plugin::gametest::BlockPredicateCallbackId callback,
    ::pumpkin::plugin::world::BlockState permutation) {
  if (g_plugin.gametest_callbacks.invoke_block_predicate) {
    return g_plugin.gametest_callbacks.invoke_block_predicate(
        callback, std::move(permutation));
  }
  return false;
}

bool exports::pumpkin::plugin::gametest_callbacks::InvokeEntityPredicate(
    ::pumpkin::plugin::gametest::EntityPredicateCallbackId callback,
    std::reference_wrapper<const ::pumpkin::plugin::world::Entity> entity) {
  if (g_plugin.gametest_callbacks.invoke_entity_predicate) {
    return g_plugin.gametest_callbacks.invoke_entity_predicate(callback,
                                                               entity.get());
  }
  return false;
}

#include "pumpkin_api.hpp"

pumpkin::Metadata get_meta() {
  static constexpr std::string_view authors[] = {"you"};
  return {
      .name = "my-cpp-plugin",
      .version = "0.1.0",
      .authors = authors,
      .description = "A simple C++ plugin for Pumpkin",
  };
}

wit::Task<std::expected<void, wit::string>>
on_load(pumpkin::plugin::context::Context ctx) {
  (void)ctx;
  std::printf("C++ plugin loaded!\n");
  co_return {};
}

REGISTER_PUMPKIN_PLUGIN({
    .get_metadata = get_meta,
    .on_load = on_load,
})

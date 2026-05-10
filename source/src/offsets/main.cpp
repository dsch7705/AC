#include <print>
#include <meta>

#include "cube.h"

consteval auto nsdm_of(std::meta::info info)
{
  return std::define_static_array(nonstatic_data_members_of(info, std::meta::access_context::unchecked()));
}

consteval auto get_members_of(std::meta::info info)
{
  return std::define_static_array(members_of(info, std::meta::access_context::unchecked()));
}

template <std::meta::info info>
void dump_offsets() 
{
  std::println("Offsets of struct `{}`:", identifier_of(info));
  static constexpr auto nsdm = nsdm_of(info);
  template for (constexpr auto m : nsdm) {
    constexpr auto type_str = display_string_of(type_of(m));
    constexpr auto id_str   = has_identifier(m) ? identifier_of(m) : display_string_of(m);
    constexpr auto offset   = offset_of(m).bytes;
    std::println("  {} {} ({:#X})", type_str, id_str, offset);
  }
  std::println();
}

template <std::meta::info info>
concept is_complete_class = (is_type(info) && is_complete_type(info) && is_class_type(info));


int main(int argc, char** argv)
{
  template for (constexpr auto member : get_members_of(^^::)) {
    if constexpr (is_complete_class<member>) {
      if (argc == 1 || (argc > 1 && identifier_of(member) == argv[1])) {
        dump_offsets<member>();
      }
    }
  }

  return 0;
}
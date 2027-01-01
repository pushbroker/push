export module push.common:concepts.is_smart_pointer;

import std;

export namespace push::concepts {
template <typename>
struct is_smart_pointer : std::false_type {};

template <typename T, typename Deleter>
struct is_smart_pointer<std::unique_ptr<T, Deleter>> : std::true_type {};

template <typename T>
struct is_smart_pointer<std::shared_ptr<T>> : std::true_type {};

template <typename T>
struct is_smart_pointer<std::weak_ptr<T>> : std::true_type {};

template <typename T>
inline constexpr bool is_smart_pointer_v = is_smart_pointer<T>::value;
}
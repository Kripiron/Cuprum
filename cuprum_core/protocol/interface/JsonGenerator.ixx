export module cuprum.protocol.json;
import cuprum.protocol;

namespace Cuprum::Protocol::JSON {
export using json_callback_t = String (*)();

export auto gen_json(String str);
export auto gen_json(json_callback_t callback);
};  // namespace Cuprum::Protocol::JSON

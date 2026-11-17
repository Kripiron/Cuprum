export module cuprum.utils.protocol.json_generator;
import nlohmann.json;
import cuprum.utils.protocol;

namespace Cuprum::Utils::Protocol::JSON {
  export using json_callback_t = String(*)();

  export auto gen_json(String str);
  export auto gen_json(json_callback_t callback); 
};

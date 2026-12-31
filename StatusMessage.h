#pragma once


class StatusMessage{
    private:
        inline static std::string msg;
        inline static std::bitset<static_cast<size_t>(MatrixErrors::COUNT)> flags;
        inline static float remaining;
        inline static constexpr ImVec4 red_error_flag_color = {1.0f,0.0f,0.0f,1.0f};
        inline static constexpr ImVec4 normal_color = {0.2f, 0.9f, 0.2f, 1.0f};

    public:
        /*void setStatus(std::string msg,float duration = 5.0f){
            flags.reset();
            this->msg = std::move(msg);
            remaining = duration;
        }*/
        void setError (MatrixErrors err, std::string text, float duration = 5.0f){
            flags.reset();
            flags.set(ToIndex(err));
            msg = std::move(text);
            remaining = duration;
        }
        void Clear(){
            msg.clear();
            return;
        }
        void Draw(){
            if (remaining <= 0.0f || msg.empty()){
                if (!msg.empty() || flags.any());
                remaining = 0.0f;
                return;
            }
            else{
                remaining -= ImGui::GetIO().DeltaTime;
                if (flags.any()){ImGui::TextColored(red_error_flag_color,"Error : %s",msg.c_str());}
                else{ImGui::TextColored(normal_color,"Error : %s",msg.c_str());}
            }
        }
};

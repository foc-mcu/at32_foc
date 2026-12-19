#ifndef __PID_HPP
#define __PID_HPP
template <bool Incremental=false>
class pi
{
private:
    float kp_,ki_,kd_;
    float out_max_,out_min_;
    float integral_;
    float prev_err_;
    float prev_err2_;
    float prev_out_;
public:
    pi():kp_(0),ki_(0),kd_(0),out_max_(1.0f),out_min_(-1.0f),integral_(0),prev_err_(0),prev_out_(0){}
    pi(float kp,float ki,float kd,float out_max,float out_min):kp_(kp),ki_(ki),kd_(kd),out_max_(out_max),out_min_(out_min),integral_(0),prev_err_(0),prev_out_(0){}
    void set_gain(float kp,float ki,float kd){
        kp_=kp;ki_=ki;kd_=kd;
    }
    void set_limit(float out_max,float out_min){
        out_max_=out_max;out_min_=out_min;
    }
    void reset(){
        integral_=0;prev_err_=0;prev_out_=0;
    }
    float update(float target,float feedback,float dt){
        float err=target-feedback;
        float out;
        if (Incremental)
        {
            float delta=kp_*(err-prev_err2_)+ki_*err*dt+kd_*(err-2.0f*prev_err_+prev_err2_)/dt;
            out=prev_out_+delta;
            prev_err2_=prev_err_;
            prev_err_=err;
            prev_out_=out;
        }else{
            integral_+=err*dt;
            if(integral_>out_max_)integral_=out_max_;
            if(integral_<out_min_)integral_=out_min_;
            out=kp_*err+ki_*integral_+kd_*(err-prev_err_)/dt;
            prev_err_=err;
        }
        if(out>out_max_)out=out_max_;
        if(out<out_min_)out=out_min_;
        return out;
        
    }

};
#endif 
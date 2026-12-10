#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <chrono>
#include <thread>
#include <fstream>
#include <limits>
#include <map>
#include <unordered_map>
#include <cmath>
#include <cstdlib>
/*
g++ -std=c++11 part2.c++ -o part2
./part2
*/
struct Vec2
{
    int stage_number;
    double x;
    double y;
};
double sweight = 0.0;
std::string stype;
struct MaxVal {
    int stage_number;
    double x, y;
    double vel_x, vel_y;  // velocity at burnout
};

class rocket_stage{
    std::string rocket_name;
    int stage_number;
    double structure_weight;
    double fuel_weight;
    double carry_weight;
    double final_mass;
    double isp;
    bool carry_stage;
    double x;
    double y;
    double vel;
    double acc;
    double acc_x;
    double acc_y;
    double vel_x;
    double vel_y;

    public: // allows everyoen in the code

        rocket_stage(std::string rocket_name = " ",int stage_number = 0,double structure_weight = 0.0, double fuel_weight = 0.0, double carry_weight = 0.0,double final_mass = 0.0,double isp = 0.0,bool carry_stage = false,double x = 0.0,double y = 0.0,double vel = 0.0,double acc = 0.0,double acc_x=0.0,double acc_y=0.0,double vel_x = 0.0,double vel_y = 0.0)
        {
                this->rocket_name = rocket_name;
                this->structure_weight = structure_weight;
                this->fuel_weight = fuel_weight;
                this->carry_weight = carry_weight;
                this->stage_number = stage_number;
                this->carry_stage = carry_stage;
                this->isp = isp;
                this->final_mass = final_mass;
                this->x = x;
                this->y = y;
                this->vel = vel;
                this->acc = acc;
                this->acc_x = acc_x;
                this->acc_y = acc_y;
                this->vel_x = vel_x;
                this->vel_y = vel_y;
                
        }
        void set_values(std::string rn,int sn,double sw,double fw,double cw,bool cs,double fm,double ip){
                rocket_name = rn;
                stage_number = sn;
                structure_weight = sw;
                fuel_weight = fw;
                carry_weight = cw;
                carry_stage = cs;
                final_mass = fm;
                isp = ip;
        }
        void display_stage() {
        std::cout << "Rocket Name: " << rocket_name << "\n";
        std::cout << "Stage Number: " << stage_number << "\n";
        std::cout << "Structure Weight: " << structure_weight << "\n";
        std::cout << "Fuel Weight: " << fuel_weight << "\n";
        std::cout << "Carry Weight: " << carry_weight << "\n";
        std::cout << "Carry Stage: " << (carry_stage ? "Yes" : "No") << "\n";
        std::cout << "Final Mass: " << final_mass << "\n";
        std::cout << "ISP: " << isp << "\n";
        std::cout << "-----------------------------\n";
        }
        std::string get_rocket_name() {return rocket_name;}
        int get_stage_number(){return stage_number;}
        double get_structure_weight() { return structure_weight; }
        double get_fuel_weight() { return fuel_weight; }
        double get_carry_weight() { return carry_weight; }
        double get_final_mass() { return final_mass; }
        bool get_carry_stage() { return carry_stage; }
        double get_isp(){ return isp;}
        double get_vel(){ return vel;}
        double get_vel_x(){return vel_x;}
        double get_vel_y(){return vel_y;}
        double get_acc(){return acc;}
        double get_acc_x(){return acc_x;}
        double get_acc_y(){return acc_y;}
        void edit_stage(int sn,double sw,double fw,double cw,bool cs,double fm,double ip)
        {
            stage_number = sn;
            structure_weight = sw;
            fuel_weight = fw;
            carry_weight = cw;
            carry_stage = cs;
            final_mass = fm;
            isp = ip;
        }
        void update_data(double updated_vel = 0.0,double updated_acc = 0.0,double updated_acc_x=0.0,double updated_acc_y=0.0,double updated_vel_x = 0.0,double updated_vel_y = 0.0){
            vel = updated_vel;
            acc = updated_acc;
            acc_x = updated_acc_x;
            acc_y = updated_acc_y;
            vel_x = updated_vel_x;
            vel_y = updated_vel_y;
        }


};

class Satellite{
    std::string rocket_name;
    int number = 0;
    std::string name;
    double x_pose = 0.0;
    double y_pose = 0.0;
    double theta = 0.0;
    double weight = 0.0;
    bool success = false;
    std::string type;
    public:
        Satellite(std::string rocket_name = " ",std::string name = " " , double x_pose = 0.0, double y_pose = 0.0,double weight = 0.0,std::string type = " ",bool success = false){
            this->rocket_name = rocket_name;
            this->name = name;
            this->x_pose = x_pose;
            this->y_pose = y_pose;
            this->weight = weight;
            this->type = type;
            this->success = success;
        }

        void set_sat_values(std::string rn = " ",std::string sname = " ", double inital_x_pose = 0.0, double inital_y_pose = 0.0,double sweight = 0.0,std::string stype = " ",bool orbit_success = false){
            rocket_name = rn;
            name = sname;
            x_pose = inital_x_pose;
            y_pose = inital_y_pose;
            weight = sweight;
            type = stype;
            success = orbit_success;
        }
        int get_sat_number(){return number;}
        std::string get_sat_name(){return name;}
        double get_sat_weight() { return weight; }
        bool was_sat_success() { return success; }
        std::string get_rocket_name() {return rocket_name;}
};
std::vector<Satellite> satellite;
void display_Satellite_Menu(){
    std::cout << "------------MENU------------" << std::endl;
    std::cout << "[1] Select 1 to see the list of your Satellite" << std::endl;
    std::cout << "[2] Select 2 to check a specific Satellite " << std::endl;
    std::cout << "Enter Number Below" << std::endl;
}
void display_error(int error_number){
    if(error_number == 303){
        std::cout << "Invlaid ISP Entered" << std::endl;
    }
    else if(error_number == 304){
        std::cout << "Error Invalid Option send" << std::endl;
    }
    else if(error_number == 305){
        std::cout << "Launch failed TWR is less then 1 " << std::endl;
    }
    else if(error_number == 306){
        std::cout << "Please Calculate the Final Velocity first " << std::endl;
    }
    else if(error_number == 307){
        std::cout << "Please Select a valid Orbit in Option 3" << std::endl;
    }

}
void display_menu()
{
    std::cout << "------------MENU------------" << std::endl;
    std::cout << "[1] Select 1 to add a stage " << std::endl;
    std::cout << "[2] Select 2 to check a specific stage " << std::endl;
    std::cout << "[3] Select 3 to Calculate the orbit you want" << std::endl;
    std::cout << "[4] Select 4 to calculate delta V  "<< std::endl;
    std::cout << "[5] Select 5 to track satelties progress "<< std::endl;
    std::cout << "[6] Select 6 Create a Txt file of the rocket "<< std::endl;
    std::cout << "[7] Select 7 To end the program "<< std::endl;
    std::cout << "Enter Number Below" << std::endl;

}
void sat_type(){
    std::cout << "\n=== Satellite Types Menu ===\n";
    std::cout << "1. Communication Satellites Weight:6,000kg \n";
    std::cout << "2. Weather Satellites Weight:1,000kg\n";
    std::cout << "3. Navigation Satellites Weight:1,600kg\n";
    std::cout << "4. Earth Observation Satellites Weight:100kg\n";
    std::cout << "5. Scientific Satellites Weight:10,000kg\n";
    std::cout << "6. Reconnaissance (Spy) Satellites Weight:500kg\n";
    std::cout << "7. Space Exploration Satellites Weight:10,000kg\n";
    std::cout << "8. CubeSats and NanoSats Weight: 10kg\n";

}
std::string assign_type(int selected_number){
    std::string type;
    if(selected_number == 1){
        type= "Communication Satellites";
    }else if(selected_number == 2){
        type= "Weather Satellites";
    }else if(selected_number == 3){
        type= "Navigation Satellites";
    }else if(selected_number == 4){
        type= "Earth Observation Satellites";
    }
    else if(selected_number == 5){
        type= "Scientific Satellites"; 
    }
    else if(selected_number == 6){
        type= "Reconnaissance (Spy) Satellites";  
    }
    else if(selected_number == 7){
        type= "Space Exploration Satellites";  
    }
    else if(selected_number == 8){
        type= "CubeSats and NanoSats";  
    }
    return type;
}
double sat_weight(int selected_number){
    double weight;
    if(selected_number == 1){
       weight = 6000;
    }else if(selected_number == 2){
        weight = 1000;
    }else if(selected_number == 3){
        weight = 1600;
    }else if(selected_number == 4){
        weight = 100;
    }
    else if(selected_number == 5){
        weight=10000; 
    }
    else if(selected_number == 6){
        weight=500;
    }
    else if(selected_number == 7){
        weight=10000;
    }
    else if(selected_number == 8){
        weight=10;
    }
    return weight;
}

void display_change_menu()
{
    std::cout <<"Enter [1] to change the empty mass (rocket structure) "<< std::endl;
    std::cout <<"Enter [2] to change the fuel mass (rocket fuel )"<< std::endl;
    std::cout <<"Enter [3] to change the Payload "<< std::endl;
    std::cout <<"Enter [4] to Change the engine "<< std::endl;
    std::cout <<"Enter [5] to Push the Changes "<< std::endl;

}

void display_locations(){
    std::cout << "------------Launch Sites Options------------" << std::endl;
    std::cout << "[1][Kennedy Space Center LC-39] [28.6°N]" <<std::endl; // 6,373.3 
    std::cout << "[2][Baikonur Cosmodrome] [45.9°N]" <<std::endl;//6,368.5 
    std::cout << "[3][Xichang Satellite Launch Center][28.2°N]" <<std::endl;// 6,373.4
    std::cout << "[4][Satish Dhawan Space Centre][13.7°N]" <<std::endl;//6,377.3 
    std::cout << "[5][Guiana Space Centre, Kourou][5.2°N]" <<std::endl;//6,377.9
    std::cout << "Please Enter your launch site"<<std::endl;
}
std::vector<rocket_stage> rocket;
double merlin1d_thrust = 845000.0; // N
double raptor2_thrust = 2300000.0; // N
double rs25_thrust = 2300000.0; // N
double rd180_thrust = 4150000.0; // N
double f1_thrust = 6770000.0; // N


double check_isp_thrust(int isp){
    double thrust = 0.0;
    if(isp != 0)
    {
        if(isp == 348)
        {
            thrust = merlin1d_thrust;

        }else if(isp == 350)
        {
            thrust = raptor2_thrust;

        }
        else if(isp == 450)
        {
            thrust = rs25_thrust;

        }
        else if(isp == 452)
        {
            thrust = rd180_thrust;

        }
        else if(isp == 452)
        {
            thrust = rd180_thrust;

        }
        else if(isp == 304){
            thrust =  f1_thrust;
        }
        else{
            std::cout << "Error"<< std::endl;
        }

    }
    else{
        display_error(303);
    }
    return thrust;
    

}
int select_engine(){
    std::vector<std::pair<int, double>> isp_thrust;
    double isp;

    std::cout << "Select your engine " << std::endl;
    int select_engine;

    std::cout << "[1] To Select Merlin 1D [348s] " << std::endl;
    std::cout << "[2] To Select Raptor 2 [350s] " << std::endl;
    std::cout << "[3] To Select RS-25 [450s]" << std::endl;
    std::cout << "[4] To Select RD-180 [452s]"<< std::endl;
    std::cout << "[5] To Select F-1 (Saturn V) [304s]"<< std::endl;
    std::cout << "Enter Your choice below" << std::endl;
    std::cin >> select_engine;

    if(select_engine==1)
    {
        isp = 348;

    }else if (select_engine==2)
    {
        isp = 350;
       
    }else if (select_engine==3)
    {
        isp = 450;
        
    }else if (select_engine==4)
    {
        isp = 452;
       
    }else if (select_engine==5)
    {
        isp = 304;
       
    }

    return isp;
}

std::vector<Satellite> newsat;

void add_Satellite(std::string rocketname,std::string sname , double inital_x_pose, double inital_y_pose,double sweight,std::string stype,bool orbit_success,std::vector<Satellite> &sat,Satellite &newsat){
    bool proceed_flag = false;
    for(auto &stage : sat){
        if(stage.get_rocket_name() == rocketname){
            std::cout<< "Warning there is already a Satellite for the " << stage.get_rocket_name() << std::endl;
            return;
        }
        
    }
    newsat.set_sat_values(rocketname,sname,inital_x_pose,inital_y_pose,sweight,stype,orbit_success);
    sat.push_back(newsat);
}
std::string sname;

void add_stage(std::string rocket_name,int rocket_stage_number,int stage_input,int max_number_stage,rocket_stage &new_stage,std::vector<rocket_stage> &rocket,std::vector<Satellite> &sat,Satellite &newsat){
    std::cout << "[DEBUG] Rocket stage max is " << max_number_stage 
              << ", rocket_stage_number = " << rocket_stage_number << std::endl;
    double structure_weight=0.0;
    double fuel_weight=0.0;
    double carry_weight=0.0;
    double final_mass = 0.0;
    bool carry_stage=false;
    int stage_number;
    double selected_isp;
    double percent;
    bool valid = false;

    std::cout<< "Rocket stage max is "<< max_number_stage  << std::endl;
    if(rocket_stage_number <= max_number_stage)
    {
    if(rocket_stage_number!=max_number_stage)
    {
        while(valid!=true){
            std::cout << "This is the non carrying stage You cant add a payload here" << std::endl;
            std::cout << "Enter your empty mass of stage "<< rocket_stage_number << " (Structure without fuel)" << std::endl;
            std::cin >> structure_weight;
            std::cout << "Enter the fuel mass of stage  (How much fuel)" << std::endl;
            std::cin >> fuel_weight;
            stage_number = rocket_stage_number;
            final_mass=structure_weight+fuel_weight;
            percent = fuel_weight / final_mass;
            std::cout << " Percent is " << percent << std::endl;
            if(percent <= 0.7){
                std::cout << "Warning Too Much Dead Weight" << std::endl;
            }
            else if(percent >= 0.7  && percent <=0.9){
                std::cout << "Success real orbital class stage" << std::endl;
                valid = true;

            }
            else if(percent > 0.9 && percent <= 0.95){
                std::cout << "Caution: Very high fuel ratio, aggressive stage" << std::endl;
                valid = true;
            }
            else if(percent > 0.95)
            {
                std::cout << "extremely aggressive Try again" << std::endl;
                

            }
        }
        carry_weight = 0.0;
        carry_stage=false;
        selected_isp = select_engine();
        new_stage.set_values(rocket_name,stage_number, structure_weight, fuel_weight, carry_weight, carry_stage, final_mass,selected_isp);
        rocket.push_back(new_stage);
        rocket[rocket_stage_number-1].display_stage();

    }
    else{
        std::cout << "This is the Payload stage You can add a payload here" << std::endl;
        std::cout << "Enter your empty mass of stage "<< rocket_stage_number <<" (Structure without fuel)" << std::endl;
        std::cin >> structure_weight;
        std::cout << "Enter the fuel mass of the payload (How much fuel)" << std::endl;
        std::cin >> fuel_weight;
        int counter;
        double inital_x_pose = 0.0;
        double inital_y_pose = 0.0;
        double sweight = 0.0;
        std::string stype;
        bool orbit_success = false;
        std::cout << "Enter your details about the Satellite below" << std::endl;
        std::cout<< "Enter the name for your Satellite below " << std::endl;
        std::cin>>sname;
        int selected_number;
        sat_type();
        std::cout<< "Select the type of Satellite below " << std::endl;
        std::cin>>selected_number;
        stype = assign_type(selected_number);
        sweight = sat_weight(selected_number);
        stage_number = rocket_stage_number;
        final_mass=structure_weight+fuel_weight + sweight;
        carry_stage=true;
        selected_isp = select_engine();
        new_stage.set_values(rocket_name,stage_number, structure_weight, fuel_weight, sweight, carry_stage, final_mass,selected_isp);
        rocket.push_back(new_stage);
        rocket[rocket_stage_number-1].display_stage();
    }

    }else{
        std::cout<< "You have hit the max for your stages " << std::endl;
    }
    
                
}

// set rocket stages
double gravity_loss = 1500;
double drag_loss = 200;
bool check_carry_stage = false;

double gravity = 9.81;
double earth_radius =  6371000;

double delta_v_required = 0.0;
using namespace std::chrono;
bool final_cal = false;
bool selected_orbit = false;
bool orbit_succ = false;
//last_time = current_time;
/*
orbit_velocity = sqrt((G * earth_mass)/radius);
That's literally solving that equation for v. So you already did it!
For the kinematic simulation in case 5 you don't actually need that equation again — you just need the acceleration version which is:
cppax = -G * earth_mass * x / (r*r*r);
ay = -G * earth_mass * y / (r*r*r);
// update velocity using acceleration
vx += ax * dt;
vy += ay * dt;
x = x₀ + v·t + ½·a·t²

// update position using velocity
x += vx * dt;
y += vy * dt;

TWR = Thrust / (total_mass * 9.81)
You need TWR > 1 or the rocket literally can't lift off  thrust isn't beating gravity.
*/
int main() {
    int option = 0;
    int rocket_stage_counter = 0;
    int stage_number = 0;
    rocket_stage new_stage; 
    Satellite new_sat;
    int rocket_stage_max ;
    bool select_number = false;
    Satellite sat1, sat2, sat3;
    sat1.set_sat_values("ISRO-PSLV", "IRNSS-1A", 1000.5, 6727.3, 1600, "Navigation Satellites", true);
    sat2.set_sat_values("SpaceX-F9", "Starlink-42", 550.2, 6921.0, 500, "Communication Satellites", true);
    sat3.set_sat_values("ISRO-GSLV", "INSAT-4B", 8200.7, 42157.8, 6000, "Communication Satellites", true);
    satellite.push_back(sat1);
    satellite.push_back(sat2);
    satellite.push_back(sat3);
    auto last_time = steady_clock::now();
    while(true)
    {
        auto current_time = steady_clock::now();
        auto ms = duration_cast<milliseconds>(current_time - last_time).count();
        std::chrono::duration<double> elapsed = current_time - last_time;
        double dt = elapsed.count();  // dt in seconds
        std::this_thread::sleep_for(milliseconds(100));
        int stage_input;
        std::string rocket_name;
        if(!select_number){

            std::cout<< "How many stages would you like to have ? [Max Number 4]" << std::endl;
            std::cin >> stage_input;
            if(stage_input > 4)
            {
                std::cout<< "Warning you many only have a Max Number of 4 stages " << std::endl;
                std::cout<< "You will be given 3 stages " << std::endl;
                rocket_stage_max = stage_input;
                std::cout << "Please Enter the name for your Rocket " << std::endl;
                std::cin >> rocket_name;
            }
            else{
                std::cout<< "You Have selected to have "<< stage_input <<" stages for your rocket " << std::endl;
                rocket_stage_max = stage_input;
                std::cout << "Please Enter the name for your Rocket " << std::endl;
                std::cin >> rocket_name;

            }

            select_number = true;

        }
        std::cout << "Your rocket name is " << rocket_name << std::endl;
        std::cout<< "You Have selected to have "<< stage_input <<" stages for your rocket "<< std::endl;
        std::cout << "Time => "<< dt << std::endl;
        display_menu();
        std::cin >> option;
        if (std::cin.fail()) {
        std::cin.clear(); 
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid input. Please enter a number.\n";
        continue; 
    }
        switch (option)
        {
        case 1:{
            std::cout << "Add stage to your rocket"<<std::endl;

            stage_number = stage_number+1;
            add_stage(rocket_name,stage_number,stage_input,rocket_stage_max,new_stage,rocket,satellite,new_sat);
            break;
        }
        case 2:{
            std::cout<< "Select the stage you want to examine" << std::endl;
            int change;
            int choice;
            std::cin >> stage_number;
            double structure_weight=0.0;
            double fuel_weight=0.0;
            double carry_weight=0.0;
            double final_mass = 0.0;
            bool carry_stage=false;
            for (auto &stage : rocket){

                if(stage_number==stage.get_stage_number())
                {
                    stage.display_stage();
                    std::cout<< "Would you like to change anything " << std::endl;
                    std::cout << "Enter [1] to change , Enter [2] to keep it the same" << std::endl;
                    std::cin >> change;
                    if(change == 1)
                    {
                        double orig_structure_weight=stage.get_structure_weight();
                        double orig_fuel_weight=stage.get_fuel_weight();
                        double orig_carry_weight=stage.get_carry_weight();
                        double orig_final_mass = stage.get_final_mass();
                        bool orig_carry_stage=stage.get_carry_stage();
                        int change_number = 0;
                        
                        while(choice!=5)
                        {
                            double new_isp;
                            display_change_menu();
                            std::cin >> choice;
                        if(choice == 1)
                        {
                            std:: cout << "Enter the new structure weight The current Structure weight is " << stage.get_structure_weight() << std::endl;
                            std::cin >> structure_weight;
                            change_number = change_number +1;
                        }
                        if(choice == 2)
                        {
                            std:: cout << "Enter the new fuel weight The current fuel weight is " << stage.get_fuel_weight() << std::endl;
                            std::cin >> fuel_weight;
                            change_number = change_number +1;
                            
                        }
                        if(choice == 3 && stage_number == 3)
                        {

                            std:: cout << "Enter the new Payload weight The current payload weight is " << stage.get_carry_weight() << std::endl;
                            std::cin >> carry_weight;
                            change_number = change_number +1;
                            
                        }
                        else{
                            carry_weight = orig_carry_weight;
                            carry_stage = orig_carry_stage;
                        }
                        if(choice == 4)
                        {
                            
                            std:: cout << "Enter the new ISP rate the current ISP is " << stage.get_isp() << std::endl;
                            int select_engine;
                            std::cout << "[1] To Select Merlin 1D [348s] " << std::endl;
                            std::cout << "[2] To Select Raptor 2 [350s] " << std::endl;
                            std::cout << "[3] To Select RS-25 [452s]" << std::endl;
                            std::cout << "[4] To Select RD-180 [452s]"<< std::endl;
                            std::cout << "[5] To Select F-1 (Saturn V) [304s]"<< std::endl;
                            std::cout << "Enter Your choice below" << std::endl;
                            std::cin >> select_engine;
                            if(select_engine==1)
                            {
                                new_isp = 348;
                            }
                            else if (select_engine==2)
                            {
                                new_isp = 350;
                            }
                            else if (select_engine==3)
                            {
                                new_isp = 452;
                            }
                            else if (select_engine==4)
                            {
                                new_isp = 452;
                            }
                            else if (select_engine==5)
                            {
                                new_isp = 304;
                            }
                        }
                        if(choice == 5)
                        {
                            if(structure_weight== 0.0)
                            {
                                structure_weight = orig_structure_weight;
                            }
                            if(fuel_weight== 0.0)
                            {
                                fuel_weight = orig_fuel_weight;
                            }
                            if(carry_weight==0.0)
                            {
                                carry_weight = orig_carry_weight;
                                carry_stage = orig_carry_stage;

                            }
                            double final_mass = structure_weight + fuel_weight + carry_weight;
                            stage.edit_stage(stage_number,structure_weight,fuel_weight,carry_weight,carry_stage,final_mass,new_isp);
                            stage.display_stage();

                        }  
                    }

                    }    
                }
            }
            break;
        }
        case 4:{
            double payload;
            final_cal = true;
            std::vector<std::pair<int, double>> final_mass;
            std::vector<std::pair<int, double>> empty_mass;
            std::vector<std::pair<int, double>> fuel_weight;
            std::vector<double> inital_mass;
            std::vector<std::pair<int, double>> stage_isp;
            std::vector<std::pair<int, double>> vel;
            if(selected_orbit == true)
            {
            for (auto &stage : rocket){
                final_mass.emplace_back(stage.get_stage_number(),stage.get_final_mass());
                empty_mass.emplace_back(stage.get_stage_number(),stage.get_structure_weight());
                stage_isp.emplace_back(stage.get_stage_number(),stage.get_isp());
                vel.emplace_back(stage.get_stage_number(),(stage.get_isp() * 9.81));
                fuel_weight.emplace_back(stage.get_stage_number(),stage.get_fuel_weight());

            }
            std::vector<std::pair<int, double>> delta_v_vector;
            double delta_v;
            double total_delta_v = 0.0;
            double current_empty_mass = 0.0;
            double ve = 0.0;
            double all_inital_mass =  0.0;
            double all_final_mass = 0.0;
            double fuel_mass = 0.0;
            int counter = 0;
            double remaining_mass = 0.0;
            for(int i = 0 ; i < final_mass.size();i++)
            {
                remaining_mass+=final_mass[i].second;
            }
            for (auto &stage : rocket){
                ve = vel[counter].second;
                current_empty_mass = empty_mass[counter].second;
                fuel_mass = fuel_weight[counter].second;
                delta_v = ve * std::log(remaining_mass / (remaining_mass - fuel_mass));
                total_delta_v += delta_v;
                remaining_mass -= fuel_mass;
                remaining_mass -= current_empty_mass;
                counter++;
            }

            std:: cout << "Total Vel " << total_delta_v << std::endl;
            
             std:: cout << "Total del v required "<< delta_v_required << std::endl;

            if(total_delta_v > delta_v_required){
                std::cout << "Congrats your rocket reaches your target" << std::endl;
                int option = 0;

                std::cout << "Would you like to launch your rocket the " << rocket_name << std::endl;
                std::cout << "Enter [1] to Launch \n Enter [2] to Abort " << std::endl;
                std:: cin >> option;
                int isp_value;
                double select_Thrust;
                double TWR;
                bool success = false;
                double current_burn_rate;
                double first_thrust_power = 0.0;
                if(option == 1){
                    for (auto &stage : rocket){
                        if(stage.get_stage_number()==1)
                        {
                            isp_value = stage.get_isp();
                            stage.get_final_mass();
                            select_Thrust = check_isp_thrust(isp_value); 
                            first_thrust_power = select_Thrust * 4.0;

                        }
                    }
                    double final_total_mass = 0.0;
                    int mass_counter = 0;
                    for (auto &stage : rocket){
                        if(mass_counter<stage_input)
                        {
                            final_total_mass += stage.get_final_mass();
                            mass_counter++;
                            
                        }else{
                            std::cout << "Final mass"<< std::endl;
                        }
                    }
                    //TWR = Thrust / (total_mass * 9.81)
                    std::cout << "Final mass " <<final_total_mass << std::endl;
                    TWR = first_thrust_power / (final_total_mass * 9.81);

                    std::cout << TWR << std::endl;
                    if(TWR < 1){
                        display_error(305);
                    }
                    else if (TWR > 1)
                    {
                        std::cout << "Rocket Launched" << std::endl;
                        success = true;

                    }
                    else{
                        display_error(304);
                    }
                    /*
                        fuel mass * (ISP*G)/Thruster force
                    */
                   
                   std::unordered_map<int ,double> time_burnout;
                   std::unordered_map<int ,double> mass_fuel_loss;
                   std::vector<MaxVal> trajectory;
                   std::vector<MaxVal> max_value;
                   double current_stage_thruster;
                   double current_stage_isp;
                   double counter_burn = 0;
                   double fuel_mass;
                   double current_stage_burnout_time = 0;
                   double Mass_loss = 0.0;
                   double prev_x,prev_y;
                   
                    if(success == true){
                        for (auto &stage : rocket){
                            current_stage_thruster = check_isp_thrust(stage.get_isp());
                            fuel_mass = stage.get_fuel_weight();
                            current_stage_isp = stage.get_isp();
                            current_stage_burnout_time = (fuel_mass * (current_stage_isp * 9.81))/current_stage_thruster;
                            time_burnout[stage.get_stage_number()] = current_stage_burnout_time;  
                            counter_burn++;
                        }
                        for (auto &stage : rocket){
                            current_stage_thruster = check_isp_thrust(stage.get_isp());
                            fuel_mass = stage.get_fuel_weight();
                            current_stage_isp = stage.get_isp();
                            Mass_loss = current_stage_thruster / (current_stage_isp * 9.81);
                            mass_fuel_loss[stage.get_stage_number()] = Mass_loss;     
                            
                        }
                        auto rocket_last_time = steady_clock::now();
                        int current_stage = 0;
                        double mass_flow_rate = 0.0;
                        double current_fuel_mass = rocket[current_stage].get_fuel_weight();
                        double acceleration = 0.0;
                        double acceleration_x = 0.0;
                        double acceleration_y = 0.0;
                        double velocity = 0.0;
                        double velocity_x = 0.0;
                        double velocity_y = 0.0;
                        double x = 0.0;
                        double y = 0.0;
                        int tick_count = 0;
                        int prev_counter = 0;
                        
                    while(true)
                    {
                        if(current_stage < stage_input){
                            auto rocket_current_time = steady_clock::now();
                            std::chrono::duration<double> rocket_elapsed = rocket_current_time - rocket_last_time;
                            double dt = rocket_elapsed.count();
                            std::this_thread::sleep_for(milliseconds(100));

                            // Total mass = current stage + all upper stages
                            double mass = rocket[current_stage].get_structure_weight()
                                        + rocket[current_stage].get_carry_weight() ; // satellite if carry stage
                                        
                            for (int i = current_stage + 1; i < (int)rocket.size(); i++) {
                                mass += rocket[i].get_structure_weight();
                                mass += rocket[i].get_fuel_weight();
                                mass += rocket[i].get_carry_weight();
                            }

                            mass_flow_rate = check_isp_thrust(rocket[current_stage].get_isp())
                                        / (rocket[current_stage].get_isp() * 9.81);
                            current_fuel_mass -= (mass_flow_rate * dt);

                            acceleration   = check_isp_thrust(rocket[current_stage].get_isp()) / (mass + current_fuel_mass);
                            acceleration_x = acceleration * std::cos(1.0);
                            acceleration_y = acceleration * std::sin(1.0) - 9.81;
                            velocity_x += acceleration_x * dt;
                            velocity_y += acceleration_y * dt;
                            x += velocity_x * dt;
                            y += velocity_y * dt;

                            rocket[current_stage].update_data(velocity, acceleration, acceleration_x, acceleration_y, velocity_x, velocity_y);
                            
                           
                            if (tick_count % 10 == 0 || current_stage == 0) {
                                trajectory.push_back({current_stage+1, x/1000, y/1000, velocity_x, velocity_y});
                                std::cout << "Stage " << current_stage + 1 << " | X: " << x/1000 << " | Y: " << y/1000 << "\n";
                            }
                            tick_count++;
                            rocket_last_time = rocket_current_time;

                                if(current_fuel_mass < 0){
                                    prev_counter = current_stage;
                                    int prev_tick_count = 0;
                                    double x_vel,y_vel;
                                    

                                    std::cout << "Fuel for stage " << current_stage + 1 << " is over" << std::endl;
                                    max_value.push_back({prev_counter,x/1000,y/1000,velocity_x,velocity_y});
                                    max_value.back().stage_number;
                                    max_value.back().x;
                                    x_vel = max_value.back().vel_x;  // m/s, keep as meters
                                    y_vel = max_value.back().vel_y;
                                    prev_x = x;   // meters, from main loop
                                    prev_y = y;   // meters, from main loop
                                    double ballistic_dt = 10.0;
                                    int ballistic_steps = (current_stage + 1 < stage_input) ? 20 : INT_MAX;
                                    int step = 0;
                                    while(prev_y > 0 && step < ballistic_steps){
                                        y_vel -= 9.81 * ballistic_dt;
                                        prev_x += x_vel * ballistic_dt;
                                        prev_y += y_vel * ballistic_dt;
                                        trajectory.push_back({prev_counter+1, prev_x/1000, prev_y/1000, x_vel, y_vel});
                                        step++;
                                    }
                                    current_stage++;  
                                    if(current_stage >= stage_input) {
                                        std::cout << "All stages burned out\n";
                                    }
                                    current_fuel_mass = rocket[current_stage].get_fuel_weight();
                                } else {
                                    std::cout << "Current stage " << current_stage + 1 << std::endl;
                                }

                            }else{
                                std::cout << " ------ Rocket fully deployed -------- "<< std::endl;
                                orbit_succ = true;
                                std::cout << "[DEBUG] sname at deployment = '" << sname << "'" << std::endl;
                                add_Satellite(rocket_name, sname, max_value.back().x, max_value.back().y + (earth_radius / 1000.0), sweight, stype, orbit_succ, satellite, new_sat);
                                int file_save = 0;
                                std::cout << "Would You like to save this in a file " << std::endl;
                                std::cout << "Enter your option \n[1] To save\n[2] To not save " << std::endl;
                                std::cin >> file_save;
                                if(file_save == 1){
                                        std::string filename;
                                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                            std::cout << "Enter the file name you want to save the data to: ";
                                            std::getline(std::cin, filename);
                                            std::cout << "Filename entered: " << filename << std::endl;
                                        
                                            // Attempt to open the file for writing
                                            std::ofstream outFile2(filename);
                                            if (!outFile2.is_open()) {
                                                std::cout << "Error opening file!" << std::endl;
                                                return 1;
                                            }    
                                        
                                            // Write each pose to the file
                                            for (const auto& element : trajectory) {
                                                outFile2 << "Stage Number: " << element.stage_number << " X: " << element.x << " Y: "<<element.y << " X vel: " << element.vel_x << " Y vel: "<< element.vel_y<< std::endl;
                                            }            
                                            // Close the file
                                            outFile2.close();
                                            std::string cmd = "python3 traj.py";
                                            system(cmd.c_str());
                                            
                                            break;
                                }else if(file_save == 2){
                                    std::cout << "Wont save the Trajectory" << std::endl;
                                        break;
                                }else{
                                    display_error(304);
                                }
                            }
                           

                        }

                    }

                }
                else if(option == 2)
                {
                    std::cout << "Launch prevented" << std::endl;
                    
                }else{
                    std::cout << "Invalid option send" << std::endl;
                }
            }else{
                display_error(307);
                 break; 
            }
                

            }
            else{
                std::cout << "ERROR your rocket couldnt reach your target" << std::endl;
                stage_number = 0;
            }

            break;
            }

        case 3:{
            double leo_altitude = 300000;      // 300 km LEO
            double meo_altitude = 20000000;    // 20,000 km MEO (GPS-like)
            double geo_altitude = 35786000;    // 35,786 km GEO
            double altitude;
            int select_orbit;
            double radius;
            double orbit_velocity;
            bool selected = false;
            std::cout << "Enter the orbit you wish to reach" << std::endl;
            std::cout << "[1] LEO: 300 km (7800 m/s)" << std::endl;
            std::cout << "[2] MEO: 20,000 km (3900 m/s)" << std::endl;  
            std::cout << "[3] GEO: 35,786 km (3075 m/s)" << std::endl;
            std::cout << "Enter your choice below"<<std::endl;

            std::cin>>select_orbit;
            if(select_orbit==1)
            {
                altitude = leo_altitude;
                selected = true;
                selected_orbit = true;
            }
            else if(select_orbit==2)
            {
                altitude = meo_altitude;
                selected = true;
                selected_orbit = true;
            }
            else if(select_orbit==3){
                altitude = geo_altitude;
                selected = true;
                selected_orbit = true;
            }
            else{
                std::cout << "Invalid choice " << std::endl;
                selected = false;
            }
            if(selected)
            {
                radius = earth_radius + altitude;
            }
            else if(!selected)
            {
                std::cout<< "Please retry again" << std::endl;
            }

            double earth_mass = 5.9722e24;
            double G = 6.67430e-11; 

            display_locations();
            int select_location;
            std::cin>>select_location;
            double latitude;
            double earth_radius;
            double orbit_boost;
            if(select_location == 1)
            {
                latitude=28.6;
                earth_radius = 6373300;
            }
            else if(select_location == 2)
            {
                latitude=45.9;
                earth_radius = 6368500;
            }
            else if(select_location == 3)
            {
                latitude=28.2;
                earth_radius = 6373400;
            }
            else if(select_location == 4)
            {
                latitude=13.7;
                earth_radius = 6377300;
            }
            else if(select_location == 5)
            {
                latitude=5.2;
                earth_radius = 6377900;
            }
            else{
                std::cout << "You entered a invalid option please try again later" << std::endl;
            }


            orbit_boost= 0.000073 * earth_radius * cos(latitude);

            orbit_velocity = sqrt((G * earth_mass)/radius);
            delta_v_required = (orbit_velocity + gravity_loss + drag_loss - orbit_boost) * 1.1 ;
            std::cout << "Delta v required is " << delta_v_required << std::endl;
            break;
        }
        case 5:{
            std::cout << "Satellite Orbit " << std::endl;
            display_Satellite_Menu();
            int sat_opt =0;
            std::cin >> sat_opt;
            if(sat_opt == 1){
                std::cout << "\n===== Satellite List =====\n";
                    int idx = 1;
                    for(auto &s : satellite){
                        std::cout << "[" << idx++ << "] " << s.get_sat_name() << "\n";
                    }

            }

            break;

        }
        case 6:{
            
            std::cout << "Create Progress File" << std::endl;
            if(final_cal == true){

            
            // Get file name from user
                std::string filename;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                std::cout << "Enter the file name you want to save the data to: ";
                std::getline(std::cin, filename);
                std::cout << "Filename entered: " << filename << std::endl;
            
                // Attempt to open the file for writing
                std::ofstream outFile1(filename);
                if (!outFile1.is_open()) {
                    std::cout << "Error opening file!" << std::endl;
                    return 1;
                }
                // Write each pose to the file
                for (auto &stage : rocket) {
                    outFile1 << "Stage Number " << stage.get_stage_number() << "\nStructure Mass " << stage.get_structure_weight() << "\nFuel Mass "<< stage.get_fuel_weight()<< "\nCarry Stage "<< stage.get_carry_stage() << "\nCarry Mass "<< stage.get_carry_weight() << "\nStage Number "<< stage.get_stage_number() << " Final Mass (Structure Mass + Fuel Mass + Carry Mass) = " << stage.get_final_mass() << std::endl;
                }            
                 
                // Close the file
                outFile1.close();
            }
            else{
                display_error(306);
            }
            break;
              
               
        }
        case 7:{
            std::cout << "Program ending......."<<std::endl;
            return 0;
        }

        default:{
            std::cout << "Error invalid option. selected " << std::endl;
            break;
        }
        }
    }
    
    return 0;
}
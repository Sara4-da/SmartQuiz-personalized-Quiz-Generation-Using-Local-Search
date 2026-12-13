#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cmath>
using namespace std;
const int screen = 50;
const string topics[3] = {"AI", "Web", "SE"};

class Question{
   public:
    int QuestionID;
    string questionText;
    bool correctAnswer;
    string topic;
    string difficulty;
};

class questionBank{
 private:
   Question questions[100];
   int numQuestions=0;

public:
  void loadQuestions(const string& filename) {
    ifstream file(filename);
    string line;

    if (!file.is_open()) {
        cout << "Unable to open file: "
             << filename << endl;
        return;
    }

    while (numQuestions < 100 && getline(file, line)) {

        int dash = line.find('-');
        int pos = line.find('|');

        if (dash == string::npos ||
            pos == string::npos ||
            pos == 0) {
            cout << "Invalid line: " << line << endl;
            continue;
        }

        int pos2 = line.find('|', pos + 1);

        if (pos2 == string::npos) {
            cout << "Invalid line: " << line << endl;
            continue;
        }

        int answerpos = pos - 1;

        if (answerpos <= dash) {
            cout << "Invalid line: " << line << endl;
            continue;
        }

        questions[numQuestions].QuestionID =
            stoi(line.substr(0, dash));

        questions[numQuestions].questionText =
            line.substr(dash + 1, answerpos - dash - 1);

        questions[numQuestions].correctAnswer =
            (line[answerpos] == '1');

        questions[numQuestions].topic =
            line.substr(pos + 1, pos2 - pos - 1);

        questions[numQuestions].difficulty =
            line.substr(pos2 + 1);

        numQuestions++;
    }

    file.close();
}
   int getNumquestions()const{
    return numQuestions;
   }
   Question getQuestion(int index) const {
        return questions[index];
   }
};

class Player {
private:
string username;
 int score;
 int correctAnswered;
int wrongAnswered;

public:
 Player();
  void read();
 void setScore(bool);
 void display();
 void savetofile();
 void displayTop();
};

Player::Player() {
 username = "player";
 score = correctAnswered = wrongAnswered = 0;
}

void Player::read() {
 system("cls");
 cout << setw(screen) << "Enter user name: ";
 cin >> username;
}

void Player::display(){
cout<<"User Name Player "<<username<<endl;
cout<<"Score = "<<score<<endl;
cout<<"Correct Answered "<<correctAnswered<<endl;
cout<<"Wrong Answered "<<wrongAnswered<<endl;
}
void Player::setScore(bool newScore) {
if (newScore){
 correctAnswered++;
 score++;
 }
else
wrongAnswered++;
}
void Player::savetofile() {
ofstream file("player.txt", ios::out | ios::app);
 file << "User Name: " << username <<","
<< "Score: " << score <<","
<< "Correct Answers: " << correctAnswered << ","
<< "Wrong Answers: " << wrongAnswered << "\n";
file.close();
}



void Player::displayTop() {
 string usersNames[100]; // مصفوفة اسماء لاعبين كلهم
int usersScore[100]; // مصفوفة نتائج لاعبين كلهم
 int c = 0 , pos; // سي تمثيل عدد لاعبين
 string s; //
 ifstream file("player.txt");
 if (file.is_open()) {
 string line;
while (getline(file, line)) {
s = "";
pos = line.find("Score:") + 7; // موقع الذي يبدا بيه نتيجة لاعب في كل سطر
 for(pos ; line[pos] != ',' ; pos++) // نسخو نتيجة في متغير يعني نوقف إلى نهاية نتيجة يلي تنتهي في فاصلة
s += line[pos];
 usersScore[c] = stoi(s); // نخزنو نتيجة في مصفوفة ودالة هادي تحويل من قيمة سلسلة إلى عدد صحيح
pos = line.find("User Name:") + 11; // موقع الذي يباد فيه اسم لاعب في كل سطر
 s = "";
s += line[pos];
usersNames[c] = s; // نخزنو اسم لاعب في مصفوفة اسماء لاعبين
 c++; // نزيدو عدد لاعبين ب واحد
}
 file.close();
 }

for(int i = 0 ; i<c-1 ; i++){
 for(int j = i+1 ; j<c ; j++){
if(usersScore[i] < usersScore[j]){
swap(usersNames[i] , usersNames[j]);
swap(usersScore[i] , usersScore[j]);
}
 }
 }
 system("cls");
 if(c > 3) // لو عندي اكتر من 3 لاعبين مخزنين نطبع 3
 cout<<"Top 3 "<<endl;
 else cout<<"Top "<<c<<endl; // لو اقل من 3 لاعبين نعرض على عدد لاعبين مثل 2 يعرض 2
 for (int i = 0; i<3 && i<c ; i++) {
 cout << i + 1<<" - User Name : " << usersNames[i] << " Score : " << usersScore[i] << endl;
}
}

class StudentPerformance {
private:
    int correctAnswers[3] = {0, 0, 0};
    int totalAnswers[3] = {0, 0, 0};

public:

    void recordAnswer(string topic, bool correct) {
        for (int t = 0; t < 3; t++) {
            if (topic == topics[t]) {
                totalAnswers[t]++;

                if (correct)
                    correctAnswers[t]++;
                
                return;
            }
        }
    }

    double getPerformanceRate(int index) {
        if (index < 0 || index >= 3) {
            cout << "Invalid topic index." << endl;
            return 0.0;
        }
        if (totalAnswers[index] == 0)
            return 0.5;

        return double(correctAnswers[index]) / totalAnswers[index];
    }

    double getTopicScoreRate(int index) {
        if (index < 0 || index >= 3) {
            cout << "Invalid topic index." << endl;
            return 0.0;
        }
        return 1 - getPerformanceRate(index);
    }

    double getDifficulty(int index) {
        if (index < 0 || index >= 3) {
            cout << "Invalid topic index." << endl;
            return 0.0;
        }
        return 1 + 2 * getPerformanceRate(index);
    }

    void displayPerformance() {
        for (int t = 0; t < 3; t++) {
            cout << topics[t] << ": "
                 << correctAnswers[t] << "/"
                 << totalAnswers[t]
                 << " Performance = "
                 << getPerformanceRate(t)
                 << " Difficulty = "
                 << getDifficulty(t) << endl;
        }
    }
};
class FitnessFunction {
public:

    int getDifficultyValue(string difficulty) {
        if (difficulty == "easy")
            return 1;

        if (difficulty == "hard")
            return 3;

        return 0;
    }

    double evaluate(Question quiz[], int k, double p[]) {

        if (k == 0)
            return 0;

        for (int i = 0; i < k; i++) {
            for (int j = i + 1; j < k; j++) {
                if (quiz[i].QuestionID == quiz[j].QuestionID)
                    return 0;
            }
        }

        int count[3] = {0, 0, 0};
        double difficulty = 0;

        for (int i = 0; i < k; i++) {

            int t;

            for (t = 0; t < 3; t++) {
                if (quiz[i].topic == topics[t])
                    break;
            }

            if (t == 3)
                return 0;

            count[t]++;

            difficulty += fabs(
                getDifficultyValue(quiz[i].difficulty)
                - (1 + 2 * p[t])
            );
        }

        // Difficulty Matching
        double FD = 1 - difficulty / (2.0 * k);

        // Calculate topic weakness
        double totalWeakness = 0;

        for (int t = 0; t < 3; t++) {
            totalWeakness += (1 - p[t]);
        }

        // Topic Matching
        double topicError = 0;

        for (int t = 0; t < 3; t++) {

            double target;

            if (totalWeakness > 0)
                target = (1 - p[t]) / totalWeakness;
            else
                target = 1.0 / 3;

            double actual = double(count[t]) / k;

            topicError += fabs(actual - target);
        }

        double FT = 1 - topicError / 2.0;

        // Topic Diversity
        int uniqueTopics = 0;

        for (int t = 0; t < 3; t++) {
            if (count[t] > 0)
                uniqueTopics++;
        }

        double FV = double(uniqueTopics) / 3;

        // Overall Fitness
        double fitness = 0.4 * FD
                       + 0.4 * FT
                       + 0.2 * FV;

        return fitness;
    }
};


int main() {

    // 1. Load Questions
    questionBank bank;
    bank.loadQuestions("questions.txt");

    cout << "Total Questions: "
         << bank.getNumquestions() << endl;

    if (bank.getNumquestions() < 10) {
        cout << "Not enough questions!" << endl;
        return 0;
    }

    // 2. Create Player and StudentPerformance
    Player player;
    StudentPerformance s;

    player.read();

    // 3. Prepare Quiz
    const int quizSize = 25;
    Question quiz[quizSize];

    for (int i = 0; i < quizSize; i++) {
        quiz[i] = bank.getQuestion(i);
    }

    // 4. Get previous performance
    // Initially all topics have neutral performance = 0.5
    double p[3];

    for (int t = 0; t < 3; t++) {
        p[t] = s.getPerformanceRate(t);
    }

    // 5. Test Fitness before answering
    FitnessFunction f;

    double result = f.evaluate(quiz, quizSize, p);

    
    cout << "Initial Fitness = " << result << endl;
   

    // 6. Start Quiz
    int answer;
    bool correct;

    for (int i = 0; i < quizSize; i++) {

        cout << "\nQuestion " << i + 1 << endl;
        cout << quiz[i].questionText << endl;

        cout << "Topic: " << quiz[i].topic << endl;
        cout << "Difficulty: " << quiz[i].difficulty << endl;

        cout << "\nEnter your answer (1 = True, 0 = False): ";

        cin >> answer;

        while (answer != 0 && answer != 1) {
            cout << "Invalid answer! Enter 1 or 0: ";
            cin >> answer;
        }

        correct = (answer == quiz[i].correctAnswer);

        if (correct) {
            cout << "Correct Answer!" << endl;
        }
        else {
            cout << "Wrong Answer!" << endl;
        }

        // Update Player
        player.setScore(correct);

        // Update Student Performance
        s.recordAnswer(quiz[i].topic, correct);
    }

    cout << "\nPlayer Result \n";
    player.display();

    cout << "\nStudent Performance \n";
    s.displayPerformance();

    player.savetofile();

    double newP[3];

    for (int t = 0; t < 3; t++) {
        newP[t] = s.getPerformanceRate(t);
    }

    double newFitness = f.evaluate(quiz, quizSize, newP);

    cout << "\n Fitness Test \n";
    cout << "Initial Fitness = " << result << endl;
    cout << "Fitness after answering = "
         << newFitness << endl;

    return 0;
}

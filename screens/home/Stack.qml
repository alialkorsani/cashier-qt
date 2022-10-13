import QtQuick 2.15
import QtQuick.Controls
import "../../theme"
import "../../icons"

Item{


    StackView{
        anchors.fill: parent
        id :stack
        initialItem: homeScreen

    }

          Component{
            id:homeScreen
            HomeScreen{
              function navigateToPayment(){

            //  stack.push(createCategoryScreen)
            }
        }
}



}

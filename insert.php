<?php
$host="localhost";
$username="root";
$password="";
$db="Monitoring_db";
$conn=mysqli_connect($host,$username,$password,$db);
if($conn){
    echo "connection successful<br>";
}
else{
    echo "connection failed<br>";
}
 $data= json_decode(file_get_contents("php://input"),true);
 $insert=false;
if($data){

$humidity=$data['Humidity_level'];
$temperature=$data['Temperature_level'];
$insert = mysqli_query($conn, "INSERT INTO DHTsensor ( Humidity_level,Temperature_level) values('$humidity','$temperature')");
if($insert){
    echo"Data inserted successfully";
    }
    else{
        echo"Data inserted failed";
    }
}
else{
    echo "No data received";
}
?>
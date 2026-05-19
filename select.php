<?php

$host = "localhost";
$username = "root";
$password = "";
$db = "Monitoring_db";
$conn = mysqli_connect($host, $username, $password, $db);
if (!$conn) {
    die("Connection failed: " . mysqli_connect_error());
}
$select = "SELECT * FROM DHTsensor";

$select = mysqli_query($conn, $select);
if ($select) {

    if (mysqli_num_rows($select) > 0) {
        ?>
        <h1><u>Monitoring Dashboard</u>
        </h1>
        <table border="1" cellpadding="10">
            <tr>
                <th>ID</th>
                <th>Humidity</th>
                <th>Temperature</th>
                <th>Timestamp</th>
            </tr>

            <?php
            while ($row = mysqli_fetch_assoc($select)) {
            ?>

                <tr>
                    <td><?php echo $row['ID']; ?></td>
                    <td><?php echo $row['Humidity_level']; ?></td>
                    <td><?php echo $row['Temperature_level']; ?></td>
                    <td><?php echo $row['Created_at']; ?></td>
                </tr>

            <?php
            }
            ?>

        </table>

        <?php

    } else {
        echo "No data found";
    }

} else {
    echo "Error executing query: " . mysqli_error($conn);
}
mysqli_close($conn);

?>
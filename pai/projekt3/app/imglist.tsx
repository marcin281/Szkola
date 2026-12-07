import Obrazek from "./obrazek";
export default function imglist() {
    return (
        <div className="obrazy">
            <Obrazek obraz="/image1.jpg"/>
            <Obrazek obraz="/image2.jpg"/>
            <Obrazek obraz="/image3.jpg"/>
            <Obrazek obraz="/image4.jpg"/>
        </div>
    );
}
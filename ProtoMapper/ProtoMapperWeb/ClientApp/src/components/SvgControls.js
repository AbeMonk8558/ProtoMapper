import React, { useState, useEffect } from 'react';
import '../styles/SvgControls.css';

const SvgControls = ({svgPath, svgPathsData}) => {
    const [rVal, setRVal] = useState("");
    const [gVal, setGVal] = useState("");
    const [bVal, setBVal] = useState("");
    const [data, setData] = useState("");

    useEffect(() => {
        const fillColor = svgPathsData.current[svgPath.id].color;
        const data = svgPathsData.current[svgPath.id].data;

        if (fillColor !== undefined)
            setColor(fillColor[0], fillColor[1], fillColor[2]);
        else
            setColor("");

        if (data !== undefined)
            setData(svgPathsData.current[svgPath.id].data.toString());
        else
            setData("");
    }, [svgPath]);

    useEffect(() => {
        if (!isDigit(rVal) || !isDigit(gVal) || !isDigit(bVal))
            return;

        svgPathsData.current[svgPath.id].color = [rVal, gVal, bVal];
        svgPath.style.fill = `rgb(${rVal}, ${gVal}, ${bVal})`;
    }, [rVal, gVal, bVal]);

    useEffect(() => {
        if (!isDigit(data))
            return;

        svgPathsData.current[svgPath.id].data = parseFloat(data);
    }, [data]);

    function setColor(r, g, b) {
        if (g === undefined || b === undefined) {
            setRVal(r);
            setGVal(r);
            setBVal(r);
        }
        else {
            setRVal(r);
            setGVal(g);
            setBVal(b);
        }
    }

    function isDigit(str) {
        return str.length > 0 && !isNaN(str);
    }

    function checkAndSetColor(event, setColorChannel) {
        const target = event.target;
        const value = parseFloat(target.value);

        if (value < 0)
            setColorChannel("0");
        else if (value > 255)
            setColorChannel("255");
        else
            setColorChannel(target.value);
    }

    function setSvgPathData(event) {
        const target = event.target;

        setData(target.value);
    }

    function resetSvgPath() {
        setColor("");
        setData("");
        svgPathsData.current[svgPath.id] = {};
        svgPath.style.fill = null;
    }

    return (
        <div className="svg-controls">
            <h1 className="logo-color-text">{svgPath.id.match(/\d+/)}</h1>
            <div className="input-container">
                <label htmlFor="">Data</label>
                <input id="data-input" type="number" value={data} onChange={(event) => setSvgPathData(event)} />
            </div>
            <div className="color-input">
                <div className="input-container">
                    <label htmlFor="r-color-input">R</label>
                    <input id="r-color-input" type="number" min="0" max="255" value={rVal}
                        onChange={(event) => checkAndSetColor(event, setRVal)} />
                </div>
                <div className="input-container">
                    <label htmlFor="g-color-input">G</label>
                    <input id="g-color-input" type="number" min="0" max="255" value={gVal}
                        onChange={(event) => checkAndSetColor(event, setGVal)} />
                </div>
                <div className="input-container">
                    <label htmlFor="b-color-input">B</label>
                    <input id="b-color-input" type="number" min="0" max="255" value={bVal}
                        onChange={(event) => checkAndSetColor(event, setBVal)} />
                </div>
            </div>
            <button className="normal-button" type="button" onClick={resetSvgPath}>Reset</button>
        </div>
    );
}

export default SvgControls;
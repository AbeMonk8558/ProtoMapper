import axios from 'axios';
import DOMPurify from 'dompurify';
import React, { useEffect, useState, useRef } from 'react';
import '../styles/Mapper.css';
import FileInput from './FileInput';
import SvgControls from './SvgControls';
import { apiRoute } from '../ApiRouting';

const Mapper = () => {
    const [file, setFile] = useState();
    const [fileIsInvalid, setFileIsInvalid] = useState(false);
    const [mapSvg, setMapSvg] = useState();
    const [requestIsPending, setRequestIsPending] = useState(false);
    const [selectedSvgPath, setSelectedSvgPath] = useState();
    const [remountSvgControls, setRemountSvgControls] = useState(false);
    const svgPathsData = useRef();

    useEffect(() => {
        axios.get(apiRoute({ controller: "imageprocessor", action: "getexistingsvg" }))
            .then((res) => {
                if (res.data.dataExists === true)
                    setMapSvg(res.data.svg);
            });
    }, []);

    useEffect(() => {
        if (mapSvg) {
            svgPathsData.current = {};
            addSvgEventListenersAndPopulateData();
        }
    }, [mapSvg]);

    function showSvgPathActions(event) {
        setSelectedSvgPath(event.target);
    }

    function addSvgEventListenersAndPopulateData() {
        const svgPaths = document.querySelectorAll(".map-svg-container svg path");

        for (const svgPath of svgPaths) {
            svgPath.addEventListener("click", showSvgPathActions);
            svgPathsData.current[svgPath.id] = {};
        }
    }

    // function removeSvgEventListeners() {
    //     const svgPaths = document.querySelectorAll(".map-svg-container svg path");

    //     for (const svgPath of svgPaths) {
    //         svgPath.removeEventListener("click", showSvgActions);
    //     }
    // }

    function getColorFromData(data, min, max, divisions=10) {
        const colorVal = Math.floor((200 / divisions) * ((data - min) / ((max - min) / divisions)));
        return Array(3).fill(colorVal);
    }

    // function maxFromObject(obj, key) {
    //     const values = Object.values(obj);

    //     if (values.length === 0)
    //         return null;

    //     return values.reduce((acc, curr) => Math.max(acc, curr));
    // }

    // function minFromObject(obj, key) {
    //     const values = Object.values(obj);

    //     if (values.length === 0)
    //         return null;

    //     return values.reduce((acc, curr) => Math.min(acc, curr));
    // }

    function reduceFromData(compFunc) {
        const values = Object.values(svgPathsData.current);

        if (values.length === 0)
            return null;

        var res;

        for (const svgPathData of values) {
            if (svgPathData.data === undefined)
                continue;

            res = (res === undefined) ? svgPathData.data : compFunc(svgPathData.data, res);
        }

        return res;
    }

    function colorSvgPathsUsingData() {
        const minData = reduceFromData(Math.min);
        const maxData = reduceFromData(Math.max);

        for (const [svgPathId, svgPathData] of Object.entries(svgPathsData.current)) {
            if (svgPathData.data === undefined)
                continue;

                svgPathData.color = getColorFromData(
                    svgPathData.data, minData, maxData
                );
                document.querySelector(`#${svgPathId}`)
                    .style.fill = `rgb(${svgPathData.color[0]}, ${svgPathData.color[1]}, ${svgPathData.color[2]})`;
        }

        setRemountSvgControls(!remountSvgControls);
    }

    function resetAllSvgPaths() {
        for (const svgPathId of Object.keys(svgPathsData.current)) {
            svgPathsData.current[svgPathId] = {};
            document.querySelector(`#${svgPathId}`).style.fill = null;
        }

        setRemountSvgControls(!remountSvgControls);
    }

    function resizeSvgPathsUsingData() {
        const formData = new FormData();
        // const data = Object.entries(svgPathsData.current).map((pathData) => pathData.data);
        const data = new Float64Array(Object.entries(svgPathsData.current).length);
        for (let i in data) {
            data[i] = Math.random() * 100;
        }

        formData.append("data", data);

        axios.postForm(apiRoute({ controller: "imageprocessor", action: "createcartogram" }), formData)
            .then((res) => {
                setMapSvg(res.data.svg);
            })
    }

    function getSvg() {
        if (file === undefined) {
            if (!fileIsInvalid)
                setFileIsInvalid(true);

            return;
        }

        if (fileIsInvalid)
            setFileIsInvalid(false);

        const formData = new FormData();
        formData.append("imageData", file);
        //const abortCont = new AbortController();

        setRequestIsPending(true);

        axios.postForm(apiRoute({ controller: "imageprocessor", action: "createsvg" }), formData)
            .then((res) => {
                setMapSvg(res.data.svg);
            })
            .finally(() => {
                setRequestIsPending(false);
            });
    }

    return (
        <main>
            <div className="mapper-grid">
                <div className="mapper-grid-col-1">
                    <div>
                        {selectedSvgPath && <SvgControls svgPath={selectedSvgPath} svgPathsData={svgPathsData} key={remountSvgControls} />}
                    </div>
                    <div> 
                        {mapSvg && <button type="button" className="highlighted-button" onClick={colorSvgPathsUsingData}>Color Using Data</button>}
                        {mapSvg && <button type="button" className="normal-button" onClick={resetAllSvgPaths}>Reset All</button>}
                        {mapSvg && <button type="button" className="normal-button" onClick={resizeSvgPathsUsingData}>Resize Using Data</button>}
                    </div>
                </div>
                <div className="mapper-grid-col-2">
                    <div className="map-svg-container" dangerouslySetInnerHTML={{ __html: DOMPurify.sanitize(mapSvg) }}></div>
                    <div className="get-svg-controls">
                        <FileInput setFile={setFile} text="Choose Image" />
                        <button className={(!requestIsPending) ? "normal-button" : "normal-button normal-button-active"} type="button" onClick={getSvg}>
                            {(!requestIsPending && "Run") || "Running..."}
                        </button>
                    </div>
                    {fileIsInvalid && <span className="error-color-text">Input is invalid</span>}
                </div>
            </div>
        </main>
    );
}

export default Mapper;
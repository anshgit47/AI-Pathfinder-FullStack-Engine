// --- FRONTEND ENGINE CONTROLLERS ---
const gridContainer = document.getElementById('grid-container');
const btnSolve = document.getElementById('btn-solve');
const btnClear = document.getElementById('btn-clear');
const gridSlider = document.getElementById('grid-slider');
const sliderVal = document.getElementById('slider-value');
const sliderValDup = document.getElementById('slider-value-dup');
const legendTargetCoord = document.getElementById('legend-target-coord');

// Global size management parameters initialized to defaults
let ROWS = parseInt(gridSlider.value);
let COLS = parseInt(gridSlider.value);

let mapMatrix = [];
let START_ROW = 0, START_COL = 0;
let END_ROW = ROWS - 1, END_COL = COLS - 1;
let isMouseDown = false;

// --- DYNAMIC MEMORY ALLOCATION ALLOCATOR ---
function reallocateMatrixMemory() {
    mapMatrix = [];
    for (let r = 0; r < ROWS; r++) {
        let rowArray = [];
        for (let c = 0; c < COLS; c++) {
            rowArray.push(0); // Set all initial nodes to open pathways
        }
        mapMatrix.push(rowArray);
    }
    // Anchor new endpoint targets dynamically to the absolute bottom-right boundaries
    END_ROW = ROWS - 1;
    END_COL = COLS - 1;
    
    // Sync textual label updates inside interface elements
    legendTargetCoord.textContent = `(${END_ROW},${END_COL})`;
}

// --- DYNAMIC RENDERING INTERFACE MOTOR ---
function generateGridUI() {
    gridContainer.innerHTML = ''; 
    
    // Inject the current dimension number directly into the root CSS layout variable
    document.documentElement.style.setProperty('--grid-size', ROWS);

    for (let r = 0; r < ROWS; r++) {
        for (let c = 0; c < COLS; c++) {
            const cellElement = document.createElement('div');
            cellElement.classList.add('cell');
            cellElement.dataset.row = r;
            cellElement.dataset.col = c;

            if (r === START_ROW && c === START_COL) {
                cellElement.classList.add('start-node');
            } else if (r === END_ROW && c === END_COL) {
                cellElement.classList.add('end-node');
            }

            // Restore wall styling dynamically if a wall exists in our memory structure
            if (mapMatrix[r][c] === 1) {
                cellElement.classList.add('wall-node');
            }

            cellElement.addEventListener('mousedown', (e) => {
                e.preventDefault(); 
                isMouseDown = true;
                toggleWallState(r, c, cellElement);
            });

            cellElement.addEventListener('mouseenter', () => {
                if (isMouseDown) {
                    toggleWallState(r, c, cellElement);
                }
            });

            gridContainer.appendChild(cellElement);
        }
    }
}

window.addEventListener('mouseup', () => { isMouseDown = false; });

function toggleWallState(r, c, element) {
    if ((r === START_ROW && c === START_COL) || (r === END_ROW && c === END_COL)) return;

    if (mapMatrix[r][c] === 0) {
        mapMatrix[r][c] = 1;
        element.classList.add('wall-node');
    } else {
        mapMatrix[r][c] = 0;
        element.classList.remove('wall-node');
    }
}

// --- SLIDER INTERRUPT EVENT LISTENER ---
gridSlider.addEventListener('input', (e) => {
    const nextSize = parseInt(e.target.value);
    ROWS = nextSize;
    COLS = nextSize;
    
    // Update numeric readout elements on view panels
    sliderVal.textContent = nextSize;
    sliderValDup.textContent = nextSize;

    reallocateMatrixMemory();
    generateGridUI();
    console.log(`Grid canvas dynamically scaled to a fresh arena format size: ${nextSize}x${nextSize}`);
});

// --- SOLVE NETWORK ROUTINE BRIDGE ---
btnSolve.addEventListener('click', async () => {
    document.querySelectorAll('.cell').forEach(cell => cell.classList.remove('path-node'));

    let matrixString = "";
    for (let r = 0; r < ROWS; r++) {
        matrixString += mapMatrix[r].join(',');
        if (r < ROWS - 1) matrixString += "_"; 
    }

    const payloadString = `start=${START_ROW},${START_COL}&end=${END_ROW},${END_COL}&matrix=${matrixString}`;

    try {
        const response = await fetch('http://localhost:18080/', {
            method: 'POST',
            body: payloadString,
            headers: { 'Content-Type': 'text/plain; charset=utf-8' }
        });

        const data = await response.json();
        if (data.status === "success") {
            data.path.forEach(([r, c]) => {
                if ((r === START_ROW && c === START_COL) || (r === END_ROW && c === END_COL)) return;
                const cellElement = document.querySelector(`[data-row="${r}"][data-col="${c}"]`);
                if (cellElement) cellElement.classList.add('path-node');
            });
        } else {
            alert("Routing Engine Alert: No valid path exists for this configuration!");
        }
    } catch (error) {
        alert("Could not communicate with C++ backend solver engine.");
    }
});

btnClear.addEventListener('click', () => {
    reallocateMatrixMemory();
    generateGridUI();
});

// Bootstrap execution sequencing on startup initialization
reallocateMatrixMemory();
generateGridUI();